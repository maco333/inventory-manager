/**
 * @file database.cpp
 * @brief Implementation of the Database wrapper class
 *
 * This file contains all the SQL operations for the Inventory Manager.
 * Each method demonstrates proper use of prepared statements for security.
 */

#include "database.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDir>
#include <QFileInfo>
#include <QDebug>
#include <QDateTime>

// =============================================================================
// Constructor and Destructor
// =============================================================================

Database::Database(const QString& databasePath)
    : m_databasePath(databasePath)
{
    // Constructor body is empty because we use the initializer list above.
    // The database connection is NOT opened here - call open() explicitly.
    // This gives the caller control over when the connection is established.
}

Database::~Database()
{
    // RAII: Ensure the database connection is closed when the object is destroyed.
    // This prevents resource leaks even if the user forgets to call close().
    close();
}

// =============================================================================
// Connection Management
// =============================================================================

bool Database::open()
{
    // Check if already open to avoid creating duplicate connections
    if (m_db.isOpen()) {
        return true;
    }

    // Ensure the directory for the database file exists
    // QFileInfo helps us extract the directory path from the full file path
    QFileInfo fileInfo(m_databasePath);
    QDir dir = fileInfo.absoluteDir();

    // Create the directory if it doesn't exist (including parent directories)
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            qWarning() << "Database: Failed to create directory:" << dir.absolutePath();
            return false;
        }
    }

    // Create a SQLite database connection
    // "QSQLITE" is the Qt driver name for SQLite databases
    // We use a unique connection name to allow multiple Database instances
    m_db = QSqlDatabase::addDatabase("QSQLITE", "inventory_connection");

    // Set the path to the database file
    // SQLite will create the file if it doesn't exist
    m_db.setDatabaseName(m_databasePath);

    // Attempt to open the connection
    if (!m_db.open()) {
        // Log the error for debugging - QSqlError provides detailed information
        qWarning() << "Database: Failed to open database:" << m_db.lastError().text();
        return false;
    }

    // Create tables if they don't exist
    // This ensures the database is ready to use
    if (!createTables()) {
        qWarning() << "Database: Failed to create tables";
        close();  // Clean up the connection since initialization failed
        return false;
    }

    qDebug() << "Database: Successfully opened" << m_databasePath;
    return true;
}

void Database::close()
{
    // Check if there's actually a connection to close
    if (m_db.isOpen()) {
        m_db.close();
        qDebug() << "Database: Connection closed";
    }

    // Remove the database connection from Qt's connection registry
    // This is necessary to properly clean up resources
    // Note: We must store the connection name before removing
    QString connectionName = m_db.connectionName();
    m_db = QSqlDatabase();  // Reset to default-constructed object
    QSqlDatabase::removeDatabase(connectionName);
}

bool Database::isOpen() const
{
    return m_db.isOpen();
}

// =============================================================================
// Private Helper Methods
// =============================================================================

bool Database::createTables()
{
    // Create a query object associated with our database connection
    QSqlQuery query(m_db);

    // SQL statement to create the items table
    // "IF NOT EXISTS" ensures we don't get an error if the table already exists
    //
    // Column definitions:
    // - id: Auto-incrementing primary key (SQLite's INTEGER PRIMARY KEY does this)
    // - name: Item name, required (NOT NULL)
    // - category: Category for organization, optional
    // - quantity: Number in stock, defaults to 0
    // - description: Detailed text, optional
    // - location: Storage location, optional
    // - created_at: Timestamp when item was added
    // - updated_at: Timestamp when item was last modified
    QString createTableSQL = R"(
        CREATE TABLE IF NOT EXISTS items (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            category TEXT,
            quantity INTEGER DEFAULT 0,
            description TEXT,
            location TEXT,
            created_at TEXT,
            updated_at TEXT
        )
    )";

    // Execute the CREATE TABLE statement
    if (!query.exec(createTableSQL)) {
        qWarning() << "Database: Failed to create items table:" << query.lastError().text();
        return false;
    }

    qDebug() << "Database: Tables created/verified successfully";
    return true;
}

// =============================================================================
// CRUD Operations
// =============================================================================

int Database::addItem(const Item& item)
{
    // Validate that the item has required fields
    if (!item.isValid()) {
        qWarning() << "Database: Cannot add invalid item (name is required)";
        return -1;
    }

    QSqlQuery query(m_db);

    // PREPARED STATEMENT: This is the safe way to insert data!
    // The :placeholders will be replaced with actual values via bindValue()
    // This prevents SQL injection attacks
    query.prepare(R"(
        INSERT INTO items (name, category, quantity, description, location, created_at, updated_at)
        VALUES (:name, :category, :quantity, :description, :location, :created_at, :updated_at)
    )");

    // Bind each value to its placeholder
    // Even if these values contain malicious SQL, they're treated as pure data
    QDateTime now = QDateTime::currentDateTime();
    query.bindValue(":name", item.getName());
    query.bindValue(":category", item.getCategory());
    query.bindValue(":quantity", item.getQuantity());
    query.bindValue(":description", item.getDescription());
    query.bindValue(":location", item.getLocation());
    query.bindValue(":created_at", now.toString(Qt::ISODate));
    query.bindValue(":updated_at", now.toString(Qt::ISODate));

    // Execute the prepared query
    if (!query.exec()) {
        qWarning() << "Database: Failed to add item:" << query.lastError().text();
        return -1;
    }

    // Get the auto-generated ID of the newly inserted row
    // lastInsertId() returns the ID assigned by SQLite's AUTOINCREMENT
    int newId = query.lastInsertId().toInt();
    qDebug() << "Database: Added item with ID:" << newId;

    return newId;
}

bool Database::updateItem(const Item& item)
{
    // Check that the item has a valid ID (must already exist in database)
    if (item.getId() <= 0) {
        qWarning() << "Database: Cannot update item without valid ID";
        return false;
    }

    QSqlQuery query(m_db);

    // PREPARED STATEMENT for UPDATE operation
    // We update all fields except id and created_at
    // The updated_at timestamp is set to the current time
    query.prepare(R"(
        UPDATE items
        SET name = :name,
            category = :category,
            quantity = :quantity,
            description = :description,
            location = :location,
            updated_at = :updated_at
        WHERE id = :id
    )");

    // Bind all values safely
    query.bindValue(":id", item.getId());
    query.bindValue(":name", item.getName());
    query.bindValue(":category", item.getCategory());
    query.bindValue(":quantity", item.getQuantity());
    query.bindValue(":description", item.getDescription());
    query.bindValue(":location", item.getLocation());
    query.bindValue(":updated_at", QDateTime::currentDateTime().toString(Qt::ISODate));

    if (!query.exec()) {
        qWarning() << "Database: Failed to update item:" << query.lastError().text();
        return false;
    }

    // Check if any rows were actually updated
    // numRowsAffected() tells us how many rows matched the WHERE clause
    if (query.numRowsAffected() == 0) {
        qWarning() << "Database: No item found with ID:" << item.getId();
        return false;
    }

    qDebug() << "Database: Updated item ID:" << item.getId();
    return true;
}

bool Database::deleteItem(int id)
{
    if (id <= 0) {
        qWarning() << "Database: Invalid item ID for deletion:" << id;
        return false;
    }

    QSqlQuery query(m_db);

    // PREPARED STATEMENT for DELETE operation
    // Even a simple integer parameter should use binding for consistency
    query.prepare("DELETE FROM items WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qWarning() << "Database: Failed to delete item:" << query.lastError().text();
        return false;
    }

    // Verify that a row was actually deleted
    if (query.numRowsAffected() == 0) {
        qWarning() << "Database: No item found with ID:" << id;
        return false;
    }

    qDebug() << "Database: Deleted item ID:" << id;
    return true;
}

std::optional<Item> Database::getItem(int id)
{
    if (id <= 0) {
        qWarning() << "Database: Invalid item ID for retrieval:" << id;
        return std::nullopt;  // Return "no value" to indicate not found
    }

    QSqlQuery query(m_db);

    // PREPARED STATEMENT for SELECT operation
    query.prepare("SELECT * FROM items WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qWarning() << "Database: Failed to get item:" << query.lastError().text();
        return std::nullopt;
    }

    // Move to the first (and only) result row
    if (!query.next()) {
        // No row found - this is not an error, just means item doesn't exist
        return std::nullopt;
    }

    // Extract data from the query result and create an Item object
    // query.value() retrieves column values by index or name
    Item item;
    item.setId(query.value("id").toInt());
    item.setName(query.value("name").toString());
    item.setCategory(query.value("category").toString());
    item.setQuantity(query.value("quantity").toInt());
    item.setDescription(query.value("description").toString());
    item.setLocation(query.value("location").toString());
    item.setCreatedAt(QDateTime::fromString(query.value("created_at").toString(), Qt::ISODate));
    item.setUpdatedAt(QDateTime::fromString(query.value("updated_at").toString(), Qt::ISODate));

    return item;  // std::optional automatically wraps this
}

QList<Item> Database::getAllItems()
{
    QList<Item> items;
    QSqlQuery query(m_db);

    // Simple SELECT query - no user input, so no injection risk
    // But we still use a prepared statement for consistency
    // ORDER BY name makes the list alphabetically sorted
    if (!query.exec("SELECT * FROM items ORDER BY name")) {
        qWarning() << "Database: Failed to get all items:" << query.lastError().text();
        return items;  // Return empty list on error
    }

    // Iterate through all result rows
    // query.next() returns true for each row, false when done
    while (query.next()) {
        Item item;
        item.setId(query.value("id").toInt());
        item.setName(query.value("name").toString());
        item.setCategory(query.value("category").toString());
        item.setQuantity(query.value("quantity").toInt());
        item.setDescription(query.value("description").toString());
        item.setLocation(query.value("location").toString());
        item.setCreatedAt(QDateTime::fromString(query.value("created_at").toString(), Qt::ISODate));
        item.setUpdatedAt(QDateTime::fromString(query.value("updated_at").toString(), Qt::ISODate));

        items.append(item);
    }

    qDebug() << "Database: Retrieved" << items.size() << "items";
    return items;
}

// =============================================================================
// Search and Filter Operations
// =============================================================================

QList<Item> Database::searchItems(const QString& query)
{
    QList<Item> items;

    if (query.isEmpty()) {
        // Empty search returns all items
        return getAllItems();
    }

    QSqlQuery sqlQuery(m_db);

    // PREPARED STATEMENT with LIKE for partial matching
    // The % wildcards match any characters before/after the search term
    // LOWER() makes the search case-insensitive
    //
    // WARNING: Never do this: "... LIKE '%" + query + "%'"  // SQL INJECTION RISK!
    // Always use parameter binding as shown below
    sqlQuery.prepare(R"(
        SELECT * FROM items
        WHERE LOWER(name) LIKE LOWER(:query)
           OR LOWER(description) LIKE LOWER(:query)
        ORDER BY name
    )");

    // Add wildcards to the bound value, not in the SQL string
    // This is safe because the entire value (including %) is treated as data
    QString searchPattern = "%" + query + "%";
    sqlQuery.bindValue(":query", searchPattern);

    if (!sqlQuery.exec()) {
        qWarning() << "Database: Search failed:" << sqlQuery.lastError().text();
        return items;
    }

    while (sqlQuery.next()) {
        Item item;
        item.setId(sqlQuery.value("id").toInt());
        item.setName(sqlQuery.value("name").toString());
        item.setCategory(sqlQuery.value("category").toString());
        item.setQuantity(sqlQuery.value("quantity").toInt());
        item.setDescription(sqlQuery.value("description").toString());
        item.setLocation(sqlQuery.value("location").toString());
        item.setCreatedAt(QDateTime::fromString(sqlQuery.value("created_at").toString(), Qt::ISODate));
        item.setUpdatedAt(QDateTime::fromString(sqlQuery.value("updated_at").toString(), Qt::ISODate));

        items.append(item);
    }

    qDebug() << "Database: Search for" << query << "found" << items.size() << "items";
    return items;
}

QList<Item> Database::getItemsByCategory(const QString& category)
{
    QList<Item> items;

    if (category.isEmpty()) {
        // Empty category could return uncategorized items or all items
        // Here we choose to return items with empty category
        QSqlQuery sqlQuery(m_db);
        sqlQuery.prepare("SELECT * FROM items WHERE category = '' OR category IS NULL ORDER BY name");

        if (!sqlQuery.exec()) {
            qWarning() << "Database: Failed to get uncategorized items:" << sqlQuery.lastError().text();
            return items;
        }

        while (sqlQuery.next()) {
            Item item;
            item.setId(sqlQuery.value("id").toInt());
            item.setName(sqlQuery.value("name").toString());
            item.setCategory(sqlQuery.value("category").toString());
            item.setQuantity(sqlQuery.value("quantity").toInt());
            item.setDescription(sqlQuery.value("description").toString());
            item.setLocation(sqlQuery.value("location").toString());
            item.setCreatedAt(QDateTime::fromString(sqlQuery.value("created_at").toString(), Qt::ISODate));
            item.setUpdatedAt(QDateTime::fromString(sqlQuery.value("updated_at").toString(), Qt::ISODate));

            items.append(item);
        }

        return items;
    }

    QSqlQuery sqlQuery(m_db);

    // PREPARED STATEMENT for exact category match
    sqlQuery.prepare("SELECT * FROM items WHERE category = :category ORDER BY name");
    sqlQuery.bindValue(":category", category);

    if (!sqlQuery.exec()) {
        qWarning() << "Database: Failed to get items by category:" << sqlQuery.lastError().text();
        return items;
    }

    while (sqlQuery.next()) {
        Item item;
        item.setId(sqlQuery.value("id").toInt());
        item.setName(sqlQuery.value("name").toString());
        item.setCategory(sqlQuery.value("category").toString());
        item.setQuantity(sqlQuery.value("quantity").toInt());
        item.setDescription(sqlQuery.value("description").toString());
        item.setLocation(sqlQuery.value("location").toString());
        item.setCreatedAt(QDateTime::fromString(sqlQuery.value("created_at").toString(), Qt::ISODate));
        item.setUpdatedAt(QDateTime::fromString(sqlQuery.value("updated_at").toString(), Qt::ISODate));

        items.append(item);
    }

    qDebug() << "Database: Found" << items.size() << "items in category" << category;
    return items;
}

QStringList Database::getCategories()
{
    QStringList categories;
    QSqlQuery query(m_db);

    // SELECT DISTINCT returns only unique values
    // We filter out empty/null categories and sort alphabetically
    // This query is safe - no user input involved
    if (!query.exec(R"(
        SELECT DISTINCT category FROM items
        WHERE category IS NOT NULL AND category != ''
        ORDER BY category
    )")) {
        qWarning() << "Database: Failed to get categories:" << query.lastError().text();
        return categories;
    }

    while (query.next()) {
        categories.append(query.value(0).toString());
    }

    qDebug() << "Database: Found" << categories.size() << "unique categories";
    return categories;
}
