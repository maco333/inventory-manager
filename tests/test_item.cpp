/**
 * @file test_item.cpp
 * @brief Unit tests for the Item class using Google Test
 *
 * =============================================================================
 * EDUCATIONAL NOTES: Unit Testing Fundamentals
 * =============================================================================
 *
 * WHAT IS UNIT TESTING?
 * Unit testing is the practice of testing individual components (units) of
 * software in isolation. For our purposes, a "unit" is typically a single
 * class or function.
 *
 * WHY WRITE UNIT TESTS?
 * 1. CATCH BUGS EARLY - Find problems before they reach production
 * 2. DOCUMENTATION - Tests show how the code is supposed to be used
 * 3. REFACTORING SAFETY - Change code confidently knowing tests will catch breaks
 * 4. DESIGN FEEDBACK - Hard-to-test code often has design problems
 *
 * WHAT MAKES A GOOD UNIT TEST?
 * - FAST: Tests should run in milliseconds
 * - INDEPENDENT: Tests should not depend on each other
 * - REPEATABLE: Same result every time, on any machine
 * - SELF-VALIDATING: Pass or fail, no manual inspection needed
 * - TIMELY: Written close to when the code is written
 *
 * =============================================================================
 * EDUCATIONAL NOTES: The AAA Pattern (Arrange, Act, Assert)
 * =============================================================================
 *
 * Every well-structured unit test follows the AAA pattern:
 *
 * 1. ARRANGE - Set up the test conditions
 *    - Create objects you need
 *    - Configure initial state
 *    - Prepare input data
 *
 * 2. ACT - Perform the action being tested
 *    - Call the method or function under test
 *    - Usually just ONE line of code
 *    - This is what you're actually testing
 *
 * 3. ASSERT - Verify the results
 *    - Check that the outcome matches expectations
 *    - Use EXPECT_* macros (test continues on failure) or
 *      ASSERT_* macros (test stops immediately on failure)
 *
 * Example:
 *   TEST(Calculator, AddsTwoNumbers) {
 *       // Arrange
 *       Calculator calc;
 *       int a = 5, b = 3;
 *
 *       // Act
 *       int result = calc.add(a, b);
 *
 *       // Assert
 *       EXPECT_EQ(result, 8);
 *   }
 *
 * =============================================================================
 * EDUCATIONAL NOTES: Google Test TEST() Macro
 * =============================================================================
 *
 * The TEST() macro is the foundation of Google Test:
 *
 *   TEST(TestSuiteName, TestName) {
 *       // Test code here
 *   }
 *
 * - TestSuiteName: Groups related tests together (e.g., "ItemTests")
 * - TestName: Describes what this specific test verifies
 *
 * NAMING CONVENTIONS:
 * - Test suite: Name of the class/component being tested + "Tests"
 * - Test name: Should describe the expected behavior
 * - Good: TEST(ItemTests, ReturnsInvalidForEmptyName)
 * - Bad:  TEST(Tests, Test1)
 *
 * EXPECT vs ASSERT:
 * - EXPECT_*: Continues testing even if assertion fails (preferred)
 * - ASSERT_*: Stops the test immediately on failure (use when continuing is pointless)
 *
 * Common assertions:
 * - EXPECT_EQ(a, b)      - a == b
 * - EXPECT_NE(a, b)      - a != b
 * - EXPECT_TRUE(cond)    - condition is true
 * - EXPECT_FALSE(cond)   - condition is false
 * - EXPECT_GT(a, b)      - a > b
 * - EXPECT_GE(a, b)      - a >= b
 * - EXPECT_LT(a, b)      - a < b
 * - EXPECT_LE(a, b)      - a <= b
 *
 * =============================================================================
 */

#include <gtest/gtest.h>
#include "../src/item.h"

#include <QJsonDocument>

// =============================================================================
// Test Suite: ItemTests - Tests for the Item class
// =============================================================================
// These tests verify that the Item class correctly stores and manipulates
// inventory item data.
// =============================================================================

/**
 * @brief Test that the default constructor creates an empty/default item
 *
 * This tests the "zero-argument" form of the constructor.
 * A default-constructed Item should have sensible default values.
 */
TEST(ItemTests, DefaultConstructorCreatesEmptyItem) {
    // =========================================================================
    // ARRANGE - No setup needed, we're testing default construction
    // =========================================================================

    // =========================================================================
    // ACT - Create an item using the default constructor
    // =========================================================================
    Item item;

    // =========================================================================
    // ASSERT - Verify all fields have expected default values
    // =========================================================================
    // ID should be 0 (indicating "not yet saved to database")
    EXPECT_EQ(item.getId(), 0);

    // Name should be empty
    EXPECT_TRUE(item.getName().isEmpty());

    // Category should be empty
    EXPECT_TRUE(item.getCategory().isEmpty());

    // Quantity should be 0
    EXPECT_EQ(item.getQuantity(), 0);

    // Description should be empty
    EXPECT_TRUE(item.getDescription().isEmpty());

    // Location should be empty
    EXPECT_TRUE(item.getLocation().isEmpty());
}

/**
 * @brief Test that the parameterized constructor sets all values correctly
 *
 * This verifies that when we provide values to the constructor,
 * they are stored and can be retrieved correctly.
 */
TEST(ItemTests, ParameterizedConstructorSetsValuesCorrectly) {
    // =========================================================================
    // ARRANGE - Define the values we want to set
    // =========================================================================
    int expectedId = 42;
    QString expectedName = "Test Widget";
    QString expectedCategory = "Electronics";
    int expectedQuantity = 100;
    QString expectedDescription = "A test widget for unit testing";
    QString expectedLocation = "Warehouse A, Shelf 5";

    // =========================================================================
    // ACT - Create an item with all parameters
    // =========================================================================
    Item item(expectedId, expectedName, expectedCategory,
              expectedQuantity, expectedDescription, expectedLocation);

    // =========================================================================
    // ASSERT - Verify all values were set correctly
    // =========================================================================
    EXPECT_EQ(item.getId(), expectedId);
    EXPECT_EQ(item.getName(), expectedName);
    EXPECT_EQ(item.getCategory(), expectedCategory);
    EXPECT_EQ(item.getQuantity(), expectedQuantity);
    EXPECT_EQ(item.getDescription(), expectedDescription);
    EXPECT_EQ(item.getLocation(), expectedLocation);
}

/**
 * @brief Test that getters return the values set by setters
 *
 * This tests the basic getter/setter contract: if you set a value,
 * you should get the same value back.
 */
TEST(ItemTests, GettersAndSettersWorkProperly) {
    // =========================================================================
    // ARRANGE - Create an empty item to modify
    // =========================================================================
    Item item;

    // =========================================================================
    // ACT & ASSERT - Test each setter/getter pair
    // =========================================================================
    // Note: We combine Act and Assert here for each property because
    // testing them separately would make the test unnecessarily long.

    // Test setId/getId
    item.setId(123);
    EXPECT_EQ(item.getId(), 123);

    // Test setName/getName
    item.setName("Updated Name");
    EXPECT_EQ(item.getName(), "Updated Name");

    // Test setCategory/getCategory
    item.setCategory("New Category");
    EXPECT_EQ(item.getCategory(), "New Category");

    // Test setQuantity/getQuantity
    item.setQuantity(50);
    EXPECT_EQ(item.getQuantity(), 50);

    // Test setDescription/getDescription
    item.setDescription("New Description");
    EXPECT_EQ(item.getDescription(), "New Description");

    // Test setLocation/getLocation
    item.setLocation("New Location");
    EXPECT_EQ(item.getLocation(), "New Location");

    // Test setCreatedAt/getCreatedAt
    QDateTime createdTime = QDateTime::currentDateTime();
    item.setCreatedAt(createdTime);
    EXPECT_EQ(item.getCreatedAt(), createdTime);

    // Test setUpdatedAt/getUpdatedAt
    QDateTime updatedTime = QDateTime::currentDateTime().addDays(1);
    item.setUpdatedAt(updatedTime);
    EXPECT_EQ(item.getUpdatedAt(), updatedTime);
}

/**
 * @brief Test that isValid() returns false for an item with an empty name
 *
 * According to the Item class documentation, an item is only valid if
 * it has a non-empty name. This is the minimum requirement for validity.
 */
TEST(ItemTests, IsValidReturnsFalseForEmptyName) {
    // =========================================================================
    // ARRANGE - Create an item with all fields EXCEPT a valid name
    // =========================================================================
    Item itemWithEmptyName;
    itemWithEmptyName.setId(1);
    itemWithEmptyName.setCategory("Test Category");
    itemWithEmptyName.setQuantity(10);
    itemWithEmptyName.setDescription("Has everything except a name");
    itemWithEmptyName.setLocation("Some Location");
    // Note: We intentionally do NOT set the name

    // =========================================================================
    // ACT - Check validity
    // =========================================================================
    bool isValid = itemWithEmptyName.isValid();

    // =========================================================================
    // ASSERT - Should be invalid due to empty name
    // =========================================================================
    EXPECT_FALSE(isValid);
}

/**
 * @brief Test that isValid() returns true for an item with a valid name
 *
 * An item with at least a non-empty name should be considered valid.
 */
TEST(ItemTests, IsValidReturnsTrueForValidItem) {
    // =========================================================================
    // ARRANGE - Create a minimal valid item (just needs a name)
    // =========================================================================
    Item minimalValidItem;
    minimalValidItem.setName("Valid Item Name");

    // Also test a fully populated item
    Item fullyPopulatedItem(1, "Complete Item", "Category", 100,
                            "Full description", "Location A");

    // =========================================================================
    // ACT - Check validity of both items
    // =========================================================================
    bool minimalIsValid = minimalValidItem.isValid();
    bool fullyPopulatedIsValid = fullyPopulatedItem.isValid();

    // =========================================================================
    // ASSERT - Both should be valid
    // =========================================================================
    EXPECT_TRUE(minimalIsValid) << "Item with only name should be valid";
    EXPECT_TRUE(fullyPopulatedIsValid) << "Fully populated item should be valid";
}

/**
 * @brief Test that isValid() returns false for whitespace-only name
 *
 * A name that contains only spaces should not be considered valid.
 * This is an edge case that's important to test.
 */
TEST(ItemTests, IsValidReturnsFalseForWhitespaceOnlyName) {
    // =========================================================================
    // ARRANGE - Create items with various whitespace-only names
    // =========================================================================
    Item itemWithSpaces;
    itemWithSpaces.setName("   ");

    Item itemWithTabs;
    itemWithTabs.setName("\t\t");

    Item itemWithNewlines;
    itemWithNewlines.setName("\n\n");

    // =========================================================================
    // ACT & ASSERT - All should be invalid
    // =========================================================================
    // Note: This test assumes the implementation trims whitespace.
    // If your implementation doesn't, these tests document that behavior.
    EXPECT_FALSE(itemWithSpaces.isValid()) << "Spaces-only name should be invalid";
    EXPECT_FALSE(itemWithTabs.isValid()) << "Tabs-only name should be invalid";
    EXPECT_FALSE(itemWithNewlines.isValid()) << "Newlines-only name should be invalid";
}

/**
 * @brief Test that toJson() and fromJson() correctly serialize and deserialize
 *
 * This is a "round-trip" test: we convert an Item to JSON and back,
 * then verify we get the same data. This tests both methods together.
 *
 * Round-trip testing is valuable because:
 * - It tests the integration of two related methods
 * - It catches encoding/decoding mismatches
 * - It verifies data integrity through transformations
 */
TEST(ItemTests, ToJsonAndFromJsonSerializationRoundTrip) {
    // =========================================================================
    // ARRANGE - Create an item with all fields populated
    // =========================================================================
    Item originalItem;
    originalItem.setId(99);
    originalItem.setName("Serialization Test Item");
    originalItem.setCategory("Test Category");
    originalItem.setQuantity(42);
    originalItem.setDescription("Testing JSON serialization round-trip");
    originalItem.setLocation("Test Location B7");

    QDateTime createdAt = QDateTime::fromString("2024-01-15T10:30:00", Qt::ISODate);
    QDateTime updatedAt = QDateTime::fromString("2024-01-16T14:45:00", Qt::ISODate);
    originalItem.setCreatedAt(createdAt);
    originalItem.setUpdatedAt(updatedAt);

    // =========================================================================
    // ACT - Convert to JSON and back
    // =========================================================================
    QJsonObject json = originalItem.toJson();
    Item reconstructedItem = Item::fromJson(json);

    // =========================================================================
    // ASSERT - Verify all fields match the original
    // =========================================================================
    EXPECT_EQ(reconstructedItem.getId(), originalItem.getId())
        << "ID should survive round-trip";

    EXPECT_EQ(reconstructedItem.getName(), originalItem.getName())
        << "Name should survive round-trip";

    EXPECT_EQ(reconstructedItem.getCategory(), originalItem.getCategory())
        << "Category should survive round-trip";

    EXPECT_EQ(reconstructedItem.getQuantity(), originalItem.getQuantity())
        << "Quantity should survive round-trip";

    EXPECT_EQ(reconstructedItem.getDescription(), originalItem.getDescription())
        << "Description should survive round-trip";

    EXPECT_EQ(reconstructedItem.getLocation(), originalItem.getLocation())
        << "Location should survive round-trip";

    EXPECT_EQ(reconstructedItem.getCreatedAt(), originalItem.getCreatedAt())
        << "CreatedAt should survive round-trip";

    EXPECT_EQ(reconstructedItem.getUpdatedAt(), originalItem.getUpdatedAt())
        << "UpdatedAt should survive round-trip";
}

/**
 * @brief Test that toJson() produces valid JSON structure
 *
 * This test verifies the actual JSON output contains the expected keys.
 */
TEST(ItemTests, ToJsonProducesValidJsonStructure) {
    // =========================================================================
    // ARRANGE
    // =========================================================================
    Item item(1, "JSON Test", "Category", 5, "Description", "Location");

    // =========================================================================
    // ACT
    // =========================================================================
    QJsonObject json = item.toJson();

    // =========================================================================
    // ASSERT - Check that required keys exist
    // =========================================================================
    EXPECT_TRUE(json.contains("id")) << "JSON should contain 'id' key";
    EXPECT_TRUE(json.contains("name")) << "JSON should contain 'name' key";
    EXPECT_TRUE(json.contains("category")) << "JSON should contain 'category' key";
    EXPECT_TRUE(json.contains("quantity")) << "JSON should contain 'quantity' key";
    EXPECT_TRUE(json.contains("description")) << "JSON should contain 'description' key";
    EXPECT_TRUE(json.contains("location")) << "JSON should contain 'location' key";

    // Verify the values match
    EXPECT_EQ(json["id"].toInt(), 1);
    EXPECT_EQ(json["name"].toString(), "JSON Test");
    EXPECT_EQ(json["category"].toString(), "Category");
    EXPECT_EQ(json["quantity"].toInt(), 5);
}

/**
 * @brief Test that fromJson() handles missing fields gracefully
 *
 * When deserializing JSON, some fields might be missing.
 * The Item should use sensible defaults for missing fields.
 */
TEST(ItemTests, FromJsonHandlesMissingFieldsGracefully) {
    // =========================================================================
    // ARRANGE - Create JSON with only minimal fields
    // =========================================================================
    QJsonObject minimalJson;
    minimalJson["name"] = "Minimal Item";
    // Intentionally omit other fields

    // =========================================================================
    // ACT
    // =========================================================================
    Item item = Item::fromJson(minimalJson);

    // =========================================================================
    // ASSERT - Name should be set, other fields should have defaults
    // =========================================================================
    EXPECT_EQ(item.getName(), "Minimal Item");
    EXPECT_EQ(item.getId(), 0) << "Missing ID should default to 0";
    EXPECT_EQ(item.getQuantity(), 0) << "Missing quantity should default to 0";
    EXPECT_TRUE(item.getCategory().isEmpty()) << "Missing category should be empty";
}

/**
 * @brief Test that fromJson() handles empty JSON object
 *
 * Edge case: what happens when we try to create an Item from empty JSON?
 */
TEST(ItemTests, FromJsonHandlesEmptyJsonObject) {
    // =========================================================================
    // ARRANGE
    // =========================================================================
    QJsonObject emptyJson;

    // =========================================================================
    // ACT
    // =========================================================================
    Item item = Item::fromJson(emptyJson);

    // =========================================================================
    // ASSERT - Should create a default/empty item
    // =========================================================================
    EXPECT_EQ(item.getId(), 0);
    EXPECT_TRUE(item.getName().isEmpty());
    EXPECT_FALSE(item.isValid()) << "Item from empty JSON should not be valid";
}

// =============================================================================
// Additional Edge Case Tests
// =============================================================================

/**
 * @brief Test that negative quantity is stored correctly
 *
 * While negative quantities might not make business sense, the Item class
 * is a data container and should store what it's given. Business rules
 * should be enforced elsewhere.
 */
TEST(ItemTests, HandlesNegativeQuantity) {
    // =========================================================================
    // ARRANGE & ACT
    // =========================================================================
    Item item;
    item.setQuantity(-10);

    // =========================================================================
    // ASSERT - The class should store the value as given
    // =========================================================================
    EXPECT_EQ(item.getQuantity(), -10);
}

/**
 * @brief Test that special characters in strings are handled correctly
 *
 * Names and descriptions might contain quotes, unicode, or other special chars.
 */
TEST(ItemTests, HandlesSpecialCharactersInStrings) {
    // =========================================================================
    // ARRANGE & ACT
    // =========================================================================
    Item item;
    item.setName("Item with \"quotes\" and 'apostrophes'");
    item.setDescription("Unicode: \xC3\xA9\xC3\xA0\xC3\xBC (eaeu with accents)");
    item.setCategory("Category/With/Slashes");

    // =========================================================================
    // ASSERT - Special characters should be preserved
    // =========================================================================
    EXPECT_EQ(item.getName(), "Item with \"quotes\" and 'apostrophes'");
    EXPECT_TRUE(item.getDescription().contains("Unicode"));
    EXPECT_TRUE(item.getCategory().contains("/"));
}

/**
 * @brief Test that very long strings are handled correctly
 *
 * Test with strings that exceed typical buffer sizes.
 */
TEST(ItemTests, HandlesVeryLongStrings) {
    // =========================================================================
    // ARRANGE
    // =========================================================================
    QString longName = QString("A").repeated(1000);  // 1000 character name
    QString longDescription = QString("B").repeated(10000);  // 10000 char description

    // =========================================================================
    // ACT
    // =========================================================================
    Item item;
    item.setName(longName);
    item.setDescription(longDescription);

    // =========================================================================
    // ASSERT - Long strings should be stored completely
    // =========================================================================
    EXPECT_EQ(item.getName().length(), 1000);
    EXPECT_EQ(item.getDescription().length(), 10000);
    EXPECT_EQ(item.getName(), longName);
    EXPECT_EQ(item.getDescription(), longDescription);
}
