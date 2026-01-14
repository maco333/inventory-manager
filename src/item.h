/**
 * @file item.h
 * @brief Item data model class for the Inventory Manager application
 *
 * =============================================================================
 * EDUCATIONAL NOTES: Why Use a Separate Data Model Class?
 * =============================================================================
 *
 * This class follows the "Data Transfer Object" (DTO) pattern, which is a
 * fundamental concept in software architecture. Here's why we use it:
 *
 * 1. SEPARATION OF CONCERNS
 *    - The Item class is ONLY responsible for holding and validating data
 *    - It doesn't know about databases, UI, or business logic
 *    - This makes the code easier to understand, test, and maintain
 *
 * 2. DATA ENCAPSULATION
 *    - Private members prevent direct access to internal data
 *    - Getters/setters provide controlled access with validation opportunities
 *    - We can change internal representation without affecting other code
 *
 * 3. SERIALIZATION
 *    - The toJson()/fromJson() methods allow easy conversion for:
 *      - Saving to files
 *      - Sending over network
 *      - Database storage
 *    - All serialization logic is in one place
 *
 * 4. TYPE SAFETY
 *    - Using a class instead of raw data structures catches errors at compile time
 *    - The compiler ensures you're using Item objects correctly
 *
 * =============================================================================
 */

#ifndef ITEM_H
#define ITEM_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>

/**
 * @class Item
 * @brief Represents a single inventory item in the system
 *
 * This is a "Plain Old Data" (POD) or "Data Transfer Object" (DTO) class.
 * It contains no business logic - just data storage, validation, and serialization.
 *
 * Think of it like a form or record card:
 * - It has fields to fill in (members)
 * - It can check if the form is complete (isValid)
 * - It can be converted to/from a standard format (JSON)
 */
class Item
{
public:
    /**
     * @brief Constructs an Item with optional parameters
     *
     * Using default parameters allows flexible construction:
     * - Item() - creates empty item
     * - Item(1, "Widget") - creates item with id and name
     * - Item(1, "Widget", "Electronics", 10) - creates item with more fields
     *
     * @param id          Unique identifier for the item (default: 0 means "not set")
     * @param name        Display name of the item (default: empty string)
     * @param category    Category for organizing items (default: empty string)
     * @param quantity    Number of items in stock (default: 0)
     * @param description Detailed description (default: empty string)
     * @param location    Storage location (default: empty string)
     */
    explicit Item(int id = 0,
                  const QString& name = QString(),
                  const QString& category = QString(),
                  int quantity = 0,
                  const QString& description = QString(),
                  const QString& location = QString());

    /**
     * @brief Destructor
     *
     * Using 'default' tells the compiler to generate the standard destructor.
     * Since we only have simple data members (no pointers to manage),
     * the default destructor is sufficient.
     */
    ~Item() = default;

    // =========================================================================
    // GETTERS - Methods to read private data
    // =========================================================================
    // These are marked 'const' because they don't modify the object.
    // This is a promise to the compiler and other programmers.
    // =========================================================================

    /**
     * @brief Gets the unique identifier
     *
     * The ID is typically assigned by the database and should be unique
     * across all items. An ID of 0 usually means "new item, not yet saved".
     */
    int getId() const;

    /**
     * @brief Gets the item name
     *
     * The name is the primary way users identify items.
     * It should be descriptive but concise.
     */
    QString getName() const;

    /**
     * @brief Gets the category
     *
     * Categories help organize items into groups (e.g., "Electronics",
     * "Office Supplies", "Tools"). Makes searching and filtering easier.
     */
    QString getCategory() const;

    /**
     * @brief Gets the quantity in stock
     *
     * Represents the current count of this item in inventory.
     * Should never be negative in a properly functioning system.
     */
    int getQuantity() const;

    /**
     * @brief Gets the description
     *
     * A longer text field for additional details about the item
     * that don't fit in other fields.
     */
    QString getDescription() const;

    /**
     * @brief Gets the storage location
     *
     * Physical or logical location where the item is stored
     * (e.g., "Warehouse A, Shelf 3" or "Room 101").
     */
    QString getLocation() const;

    /**
     * @brief Gets the creation timestamp
     *
     * Records when this item was first added to the system.
     * Useful for auditing and sorting by age.
     */
    QDateTime getCreatedAt() const;

    /**
     * @brief Gets the last update timestamp
     *
     * Records when this item was last modified.
     * Automatically updated by setUpdatedAt() or when saving.
     */
    QDateTime getUpdatedAt() const;

    // =========================================================================
    // SETTERS - Methods to modify private data
    // =========================================================================
    // These allow controlled modification of the object's state.
    // We could add validation here if needed (e.g., reject negative quantities).
    // =========================================================================

    /**
     * @brief Sets the unique identifier
     * @param id The new ID value
     */
    void setId(int id);

    /**
     * @brief Sets the item name
     * @param name The new name (should not be empty for valid items)
     */
    void setName(const QString& name);

    /**
     * @brief Sets the category
     * @param category The new category
     */
    void setCategory(const QString& category);

    /**
     * @brief Sets the quantity
     * @param quantity The new quantity (should be >= 0)
     */
    void setQuantity(int quantity);

    /**
     * @brief Sets the description
     * @param description The new description
     */
    void setDescription(const QString& description);

    /**
     * @brief Sets the storage location
     * @param location The new location
     */
    void setLocation(const QString& location);

    /**
     * @brief Sets the creation timestamp
     * @param createdAt The creation time
     */
    void setCreatedAt(const QDateTime& createdAt);

    /**
     * @brief Sets the last update timestamp
     * @param updatedAt The update time
     */
    void setUpdatedAt(const QDateTime& updatedAt);

    // =========================================================================
    // VALIDATION & SERIALIZATION
    // =========================================================================

    /**
     * @brief Checks if the item has all required fields
     *
     * An item is considered valid if it has:
     * - A non-empty name (the bare minimum to identify an item)
     *
     * This method is useful before saving to ensure data integrity.
     *
     * @return true if the item has all required fields, false otherwise
     */
    bool isValid() const;

    /**
     * @brief Converts the item to a JSON object
     *
     * JSON (JavaScript Object Notation) is a standard format for data exchange.
     * This method "serializes" the object - converts it from memory into a
     * portable format that can be:
     * - Written to a file
     * - Sent over a network
     * - Stored in a database
     *
     * @return QJsonObject containing all item data
     */
    QJsonObject toJson() const;

    /**
     * @brief Creates an Item from a JSON object
     *
     * This is a "static factory method" - it creates new Item objects.
     * It "deserializes" JSON back into an Item object.
     *
     * Being static means you call it on the class, not an instance:
     *   Item item = Item::fromJson(jsonObject);
     *
     * @param json The JSON object containing item data
     * @return Item A new Item populated with data from the JSON
     */
    static Item fromJson(const QJsonObject& json);

private:
    // =========================================================================
    // PRIVATE MEMBER VARIABLES
    // =========================================================================
    // These are the actual data stored in each Item object.
    // They are private to enforce encapsulation - access only through methods.
    //
    // Naming convention: m_ prefix indicates "member variable"
    // This helps distinguish member variables from local variables and parameters.
    // =========================================================================

    int m_id;               ///< Unique database identifier (0 = not yet saved)
    QString m_name;         ///< Human-readable name (required field)
    QString m_category;     ///< Organizational category
    int m_quantity;         ///< Count of items in stock
    QString m_description;  ///< Extended description text
    QString m_location;     ///< Physical/logical storage location
    QDateTime m_createdAt;  ///< When item was first created
    QDateTime m_updatedAt;  ///< When item was last modified
};

#endif // ITEM_H
