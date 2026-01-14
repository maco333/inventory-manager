/**
 * @file item.cpp
 * @brief Implementation of the Item data model class
 *
 * This file contains the implementation of all Item class methods.
 * Separating declaration (.h) from implementation (.cpp) is a C++ best practice:
 *
 * 1. FASTER COMPILATION
 *    - Changes to .cpp don't require recompiling files that include the .h
 *    - Only the .cpp file needs to be recompiled
 *
 * 2. INFORMATION HIDING
 *    - Users of the class only need to see the header
 *    - Implementation details are hidden in the .cpp file
 *
 * 3. REDUCED DEPENDENCIES
 *    - The .h file has minimal #includes
 *    - Additional includes needed only for implementation go in .cpp
 */

#include "item.h"

#include <QJsonArray>

// =============================================================================
// CONSTRUCTOR
// =============================================================================

/**
 * Constructor with default parameters (implementation).
 *
 * Note: We use an "initializer list" (the : after the parentheses) instead of
 * assignment in the body. This is more efficient because:
 * - Members are constructed directly with the right values
 * - No default construction followed by assignment
 *
 * The initializer list order should match the declaration order in the class
 * to avoid potential issues with initialization dependencies.
 */
Item::Item(int id,
           const QString& name,
           const QString& category,
           int quantity,
           const QString& description,
           const QString& location)
    : m_id(id)
    , m_name(name)
    , m_category(category)
    , m_quantity(quantity)
    , m_description(description)
    , m_location(location)
    , m_createdAt(QDateTime::currentDateTime())  // Auto-set to now
    , m_updatedAt(QDateTime::currentDateTime())  // Auto-set to now
{
    // Constructor body is empty - all initialization done in initializer list
    // This is the preferred C++ style for simple initialization
}

// =============================================================================
// GETTERS
// =============================================================================
// These methods simply return the private member values.
// The 'const' keyword after the method name guarantees the method won't
// modify the object's state.
// =============================================================================

int Item::getId() const
{
    return m_id;
}

QString Item::getName() const
{
    return m_name;
}

QString Item::getCategory() const
{
    return m_category;
}

int Item::getQuantity() const
{
    return m_quantity;
}

QString Item::getDescription() const
{
    return m_description;
}

QString Item::getLocation() const
{
    return m_location;
}

QDateTime Item::getCreatedAt() const
{
    return m_createdAt;
}

QDateTime Item::getUpdatedAt() const
{
    return m_updatedAt;
}

// =============================================================================
// SETTERS
// =============================================================================
// These methods modify the private member values.
// Parameters are passed by const reference for efficiency with QString
// (avoids copying the string data).
// =============================================================================

void Item::setId(int id)
{
    m_id = id;
}

void Item::setName(const QString& name)
{
    m_name = name;
}

void Item::setCategory(const QString& category)
{
    m_category = category;
}

void Item::setQuantity(int quantity)
{
    // Note: We could add validation here to reject negative values
    // For now, we trust the caller to provide valid data
    m_quantity = quantity;
}

void Item::setDescription(const QString& description)
{
    m_description = description;
}

void Item::setLocation(const QString& location)
{
    m_location = location;
}

void Item::setCreatedAt(const QDateTime& createdAt)
{
    m_createdAt = createdAt;
}

void Item::setUpdatedAt(const QDateTime& updatedAt)
{
    m_updatedAt = updatedAt;
}

// =============================================================================
// VALIDATION
// =============================================================================

/**
 * Validates that the item has required fields.
 *
 * This is a simple validation that checks the minimum requirements.
 * In a real application, you might add more checks:
 * - Quantity >= 0
 * - Name doesn't exceed maximum length
 * - Category is from a predefined list
 * etc.
 */
bool Item::isValid() const
{
    // An item must have a name to be valid
    // trimmed() removes whitespace, so "   " is not considered a valid name
    return !m_name.trimmed().isEmpty();
}

// =============================================================================
// JSON SERIALIZATION
// =============================================================================

/**
 * Converts the Item to a JSON object.
 *
 * JSON keys are strings that identify each piece of data.
 * We use descriptive lowercase keys with underscores (snake_case)
 * which is a common convention for JSON.
 *
 * QDateTime is converted to ISO 8601 format string (e.g., "2024-01-15T14:30:00")
 * which is a standard, human-readable, and sortable format.
 */
QJsonObject Item::toJson() const
{
    QJsonObject json;

    // Store each field in the JSON object
    // QJsonObject automatically handles type conversion for basic types
    json["id"] = m_id;
    json["name"] = m_name;
    json["category"] = m_category;
    json["quantity"] = m_quantity;
    json["description"] = m_description;
    json["location"] = m_location;

    // Convert QDateTime to ISO 8601 string format
    // This format is: YYYY-MM-DDTHH:MM:SS (e.g., "2024-01-15T14:30:00")
    json["created_at"] = m_createdAt.toString(Qt::ISODate);
    json["updated_at"] = m_updatedAt.toString(Qt::ISODate);

    return json;
}

/**
 * Creates an Item from a JSON object (static factory method).
 *
 * This method handles:
 * - Reading values from JSON with type conversion
 * - Providing default values for missing fields
 * - Parsing date strings back into QDateTime objects
 *
 * Note: This is a 'static' method, meaning it belongs to the class itself,
 * not to any particular instance. It's called like: Item::fromJson(json)
 */
Item Item::fromJson(const QJsonObject& json)
{
    Item item;

    // Read each field from JSON
    // The .toInt(), .toString() methods handle type conversion
    // If a key doesn't exist, these return default values (0, "", etc.)

    item.m_id = json["id"].toInt(0);  // Default to 0 if not present
    item.m_name = json["name"].toString();
    item.m_category = json["category"].toString();
    item.m_quantity = json["quantity"].toInt(0);
    item.m_description = json["description"].toString();
    item.m_location = json["location"].toString();

    // Parse date strings back into QDateTime objects
    // If parsing fails, QDateTime::fromString returns an invalid QDateTime
    // We check for this and use current time as fallback
    QString createdAtStr = json["created_at"].toString();
    if (!createdAtStr.isEmpty()) {
        item.m_createdAt = QDateTime::fromString(createdAtStr, Qt::ISODate);
    }
    if (!item.m_createdAt.isValid()) {
        item.m_createdAt = QDateTime::currentDateTime();
    }

    QString updatedAtStr = json["updated_at"].toString();
    if (!updatedAtStr.isEmpty()) {
        item.m_updatedAt = QDateTime::fromString(updatedAtStr, Qt::ISODate);
    }
    if (!item.m_updatedAt.isValid()) {
        item.m_updatedAt = QDateTime::currentDateTime();
    }

    return item;
}
