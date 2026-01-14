/**
 * @file database.h
 * @brief Database wrapper class for the Inventory Manager application
 *
 * =============================================================================
 * EDUCATIONAL NOTES: RAII Pattern (Resource Acquisition Is Initialization)
 * =============================================================================
 *
 * This class demonstrates the RAII pattern, a fundamental C++ programming idiom:
 *
 * 1. WHAT IS RAII?
 *    - Resources (database connections, files, memory) are acquired in the constructor
 *    - Resources are automatically released in the destructor
 *    - This guarantees cleanup even if exceptions occur
 *
 * 2. WHY RAII FOR DATABASES?
 *    - Database connections are limited resources
 *    - Forgetting to close connections causes "connection leaks"
 *    - RAII ensures connections are ALWAYS closed when the Database object is destroyed
 *    - Example:
 *        {
 *            Database db("inventory.db");  // Connection opened
 *            db.addItem(item);             // Use the database
 *        }  // <-- Destructor called automatically, connection closed!
 *
 * 3. BENEFITS
 *    - Exception safety: cleanup happens even if code throws
 *    - No manual cleanup code needed at every exit point
 *    - Impossible to forget to release resources
 *
 * =============================================================================
 * EDUCATIONAL NOTES: Why Separate Database Logic from UI?
 * =============================================================================
 *
 * This class follows the "Separation of Concerns" principle:
 *
 * 1. MODULARITY
 *    - The Database class knows nothing about windows, buttons, or user interaction
 *    - The UI classes know nothing about SQL or database internals
 *    - Each component has a single, well-defined responsibility
 *
 * 2. TESTABILITY
 *    - We can test database operations without launching the GUI
 *    - We can test UI logic with mock/fake database classes
 *    - Unit tests are faster and more reliable
 *
 * 3. MAINTAINABILITY
 *    - Changing the database (e.g., SQLite to PostgreSQL) doesn't affect UI code
 *    - Redesigning the UI doesn't require changes to database code
 *    - Bug fixes are isolated to the relevant component
 *
 * 4. REUSABILITY
 *    - This Database class could be used in a CLI tool, web service, or other UIs
 *    - The same UI could work with different database backends
 *
 * =============================================================================
 * EDUCATIONAL NOTES: SQL Injection Prevention
 * =============================================================================
 *
 * SQL injection is one of the most common and dangerous security vulnerabilities:
 *
 * 1. WHAT IS SQL INJECTION?
 *    - An attacker provides malicious input that becomes part of SQL queries
 *    - Example: User enters name as: '; DROP TABLE items; --
 *    - If we concatenate strings, this could delete all data!
 *
 * 2. HOW WE PREVENT IT
 *    - We use PREPARED STATEMENTS (also called "parameterized queries")
 *    - Instead of: "SELECT * FROM items WHERE name = '" + name + "'"  // DANGEROUS!
 *    - We use:     query.prepare("SELECT * FROM items WHERE name = :name");
 *                  query.bindValue(":name", name);  // SAFE!
 *    - The database treats bound values as DATA, never as SQL code
 *
 * 3. ADDITIONAL BENEFITS OF PREPARED STATEMENTS
 *    - Better performance when executing similar queries repeatedly
 *    - Automatic handling of special characters and escaping
 *    - Cleaner, more readable code
 *
 * NEVER build SQL queries by concatenating user input with strings!
 *
 * =============================================================================
 */

#ifndef DATABASE_H
#define DATABASE_H

#include "item.h"

#include <QSqlDatabase>
#include <QList>
#include <QStringList>
#include <QString>
#include <optional>

/**
 * @class Database
 * @brief Wrapper class for SQLite database operations in the Inventory Manager
 *
 * This class encapsulates all database interactions, providing a clean API
 * for CRUD (Create, Read, Update, Delete) operations on inventory items.
 *
 * Usage example:
 * @code
 *     Database db("data/inventory.db");
 *     if (db.open()) {
 *         Item newItem(0, "Widget", "Electronics", 10);
 *         int id = db.addItem(newItem);
 *         if (id != -1) {
 *             qDebug() << "Item added with ID:" << id;
 *         }
 *     }
 * @endcode
 */
class Database
{
public:
    /**
     * @brief Constructs a Database wrapper for the specified database file
     *
     * This constructor stores the database path but does NOT open the connection.
     * Call open() to actually establish the connection.
     *
     * This two-step initialization allows:
     * - Checking if the open succeeded (via return value)
     * - Retrying the connection if it fails
     * - Configuring options before connecting
     *
     * @param databasePath Path to the SQLite database file (will be created if missing)
     */
    explicit Database(const QString& databasePath);

    /**
     * @brief Destructor - automatically closes the database connection
     *
     * This is the "Release" part of RAII. The destructor is called automatically
     * when the Database object goes out of scope or is deleted.
     *
     * We ensure the connection is properly closed to:
     * - Free system resources
     * - Flush any pending writes
     * - Allow other processes to access the file
     */
    ~Database();

    // =========================================================================
    // Connection Management
    // =========================================================================

    /**
     * @brief Opens the database connection, creating the file if necessary
     *
     * This method:
     * 1. Creates the directory structure if it doesn't exist
     * 2. Opens or creates the SQLite database file
     * 3. Creates the necessary tables if they don't exist
     *
     * @return true if connection was successful, false otherwise
     */
    bool open();

    /**
     * @brief Closes the database connection
     *
     * Safely closes the connection and releases resources.
     * Can be called multiple times without error.
     */
    void close();

    /**
     * @brief Checks if the database connection is currently open
     *
     * @return true if connected, false otherwise
     */
    bool isOpen() const;

    // =========================================================================
    // CRUD Operations (Create, Read, Update, Delete)
    // =========================================================================

    /**
     * @brief Adds a new item to the database
     *
     * The item's ID field is ignored - the database assigns a new unique ID.
     * The createdAt and updatedAt timestamps are set to the current time.
     *
     * @param item The item to add (ID will be assigned by database)
     * @return The new item's ID on success, -1 on failure
     */
    int addItem(const Item& item);

    /**
     * @brief Updates an existing item in the database
     *
     * The item is identified by its ID. All other fields are updated.
     * The updatedAt timestamp is automatically set to the current time.
     *
     * @param item The item to update (must have valid ID)
     * @return true on success, false if item not found or error occurred
     */
    bool updateItem(const Item& item);

    /**
     * @brief Deletes an item from the database
     *
     * Permanently removes the item with the specified ID.
     * This operation cannot be undone!
     *
     * @param id The ID of the item to delete
     * @return true on success, false if item not found or error occurred
     */
    bool deleteItem(int id);

    /**
     * @brief Retrieves a single item by its ID
     *
     * Uses std::optional to handle the case where the item doesn't exist:
     * - Returns std::optional containing the Item if found
     * - Returns std::nullopt if not found
     *
     * Usage:
     * @code
     *     auto result = db.getItem(42);
     *     if (result.has_value()) {
     *         Item item = result.value();
     *         // or: Item item = *result;
     *     } else {
     *         qDebug() << "Item not found";
     *     }
     * @endcode
     *
     * @param id The ID of the item to retrieve
     * @return std::optional<Item> containing the item if found, nullopt otherwise
     */
    std::optional<Item> getItem(int id);

    /**
     * @brief Retrieves all items from the database
     *
     * Returns a list of all inventory items, ordered by name.
     * For large databases, consider using pagination or filtering.
     *
     * @return QList<Item> containing all items (empty list if none or error)
     */
    QList<Item> getAllItems();

    // =========================================================================
    // Search and Filter Operations
    // =========================================================================

    /**
     * @brief Searches items by name or description
     *
     * Performs a case-insensitive search for items where the name OR
     * description contains the search query.
     *
     * Uses SQL LIKE with wildcards for partial matching:
     * - "widget" matches "Blue Widget", "Widget Pro", "My widget 2000"
     *
     * @param query The search term to look for
     * @return QList<Item> matching items (empty if none found)
     */
    QList<Item> searchItems(const QString& query);

    /**
     * @brief Retrieves all items in a specific category
     *
     * Performs an exact (case-sensitive) match on the category field.
     *
     * @param category The category to filter by
     * @return QList<Item> items in the category (empty if none found)
     */
    QList<Item> getItemsByCategory(const QString& category);

    /**
     * @brief Gets a list of all unique categories
     *
     * Useful for populating category dropdowns or filters.
     * Returns categories in alphabetical order.
     *
     * @return QStringList of unique category names
     */
    QStringList getCategories();

private:
    /**
     * @brief Creates the database tables if they don't exist
     *
     * This method is called automatically when opening the database.
     * It creates the 'items' table with all necessary columns.
     *
     * Using "CREATE TABLE IF NOT EXISTS" ensures:
     * - New databases get the table created
     * - Existing databases are not affected
     *
     * @return true if tables were created/exist, false on error
     */
    bool createTables();

    // =========================================================================
    // Private Member Variables
    // =========================================================================

    QString m_databasePath;  ///< Path to the SQLite database file
    QSqlDatabase m_db;       ///< Qt database connection object
};

#endif // DATABASE_H
