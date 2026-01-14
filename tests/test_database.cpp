/**
 * @file test_database.cpp
 * @brief Unit tests for the Database class using Google Test
 *
 * =============================================================================
 * EDUCATIONAL NOTES: Test Fixtures
 * =============================================================================
 *
 * WHAT IS A TEST FIXTURE?
 * A test fixture is a class that provides shared setup and teardown code for
 * multiple tests. It's useful when several tests need the same initial state.
 *
 * WHY USE FIXTURES?
 * 1. DRY (Don't Repeat Yourself) - Avoid duplicating setup code in each test
 * 2. Consistency - All tests start from the same known state
 * 3. Cleanup - Automatic teardown ensures resources are released
 * 4. Readability - Tests focus on what's being tested, not setup
 *
 * HOW TO CREATE A FIXTURE:
 *   class MyFixture : public ::testing::Test {
 *   protected:
 *       void SetUp() override {
 *           // Runs BEFORE each test
 *       }
 *       void TearDown() override {
 *           // Runs AFTER each test
 *       }
 *       // Member variables available to all tests
 *   };
 *
 * HOW TO USE A FIXTURE:
 *   TEST_F(MyFixture, TestName) {
 *       // 'this' gives access to fixture members
 *   }
 *
 * Note: Use TEST_F (not TEST) when using fixtures!
 *
 * =============================================================================
 * EDUCATIONAL NOTES: Testing Database Operations in Isolation
 * =============================================================================
 *
 * Databases present unique testing challenges:
 * 1. STATE - Tests can affect each other if they share a database
 * 2. SPEED - Disk I/O is slow compared to memory operations
 * 3. SETUP - Need a database with known data for consistent tests
 * 4. CLEANUP - Must reset state between tests
 *
 * SOLUTIONS:
 * 1. IN-MEMORY DATABASES
 *    - SQLite supports ":memory:" as a database path
 *    - The entire database lives in RAM - very fast!
 *    - Automatically destroyed when connection closes
 *    - Perfect for unit tests
 *
 * 2. TRANSACTION ROLLBACK
 *    - Start a transaction before each test
 *    - Rollback after each test
 *    - Database returns to original state
 *
 * 3. FRESH DATABASE PER TEST
 *    - Create a new database file for each test
 *    - Delete it after the test
 *    - Complete isolation but slower
 *
 * We use IN-MEMORY DATABASES because:
 * - Fastest option (no disk I/O)
 * - Automatic cleanup (no files to delete)
 * - Complete isolation (fresh database each time)
 * - Works with our SQLite-based Database class
 *
 * =============================================================================
 * EDUCATIONAL NOTES: TEST_F() Macro
 * =============================================================================
 *
 * TEST_F(FixtureClass, TestName) is used when you have a test fixture.
 * The "F" stands for "Fixture".
 *
 * Differences from TEST():
 * - TEST(Suite, Name) - standalone test, no fixture
 * - TEST_F(Fixture, Name) - test that uses a fixture class
 *
 * How it works:
 * 1. Google Test creates a NEW INSTANCE of your fixture for each test
 * 2. Calls SetUp() on that instance
 * 3. Runs your test code (which can access fixture members via 'this')
 * 4. Calls TearDown() on that instance
 * 5. Destroys the fixture instance
 *
 * This means:
 * - Each test gets a FRESH fixture instance
 * - Tests cannot affect each other through fixture state
 * - Setup/teardown runs for EVERY test, not just once
 *
 * =============================================================================
 */

#include <gtest/gtest.h>
#include "../src/database.h"
#include "../src/item.h"

#include <QCoreApplication>

// =============================================================================
// Test Fixture: DatabaseTestFixture
// =============================================================================
// This fixture provides a fresh in-memory database for each test.
// Using ":memory:" creates an SQLite database that exists only in RAM,
// which is perfect for fast, isolated unit tests.
// =============================================================================

/**
 * @class DatabaseTestFixture
 * @brief Provides a fresh in-memory database for each test
 *
 * Each test gets its own Database instance connected to an in-memory SQLite
 * database. This ensures:
 * - Tests don't affect each other
 * - No cleanup of test files needed
 * - Fast test execution
 */
class DatabaseTestFixture : public ::testing::Test {
protected:
    /**
     * @brief Set up the test fixture
     *
     * Called before EACH test. Creates a fresh in-memory database.
     * The ":memory:" path is special to SQLite - it creates a temporary
     * database in RAM that's automatically destroyed when closed.
     */
    void SetUp() override {
        // Create a new Database instance with an in-memory database
        // ":memory:" is a special SQLite path that creates a RAM-based database
        db = std::make_unique<Database>(":memory:");

        // Open the database - this also creates the tables
        bool opened = db->open();

        // If the database fails to open, we can't run tests
        // ASSERT_TRUE stops the test immediately on failure (unlike EXPECT_TRUE)
        ASSERT_TRUE(opened) << "Failed to open in-memory database for testing";
    }

    /**
     * @brief Tear down the test fixture
     *
     * Called after EACH test. Closes and destroys the database.
     * For in-memory databases, this also deletes all data.
     */
    void TearDown() override {
        // Close the database connection
        if (db) {
            db->close();
        }
        // unique_ptr automatically deletes the Database object
        db.reset();
    }

    /**
     * @brief Helper function to create a test item
     *
     * Creates an Item with predictable test data. Useful for reducing
     * boilerplate in tests that need to add items.
     *
     * @param name Name for the item (allows creating distinct items)
     * @return Item with test data
     */
    Item createTestItem(const QString& name = "Test Item") {
        return Item(0, name, "Test Category", 10, "Test Description", "Test Location");
    }

    // The database instance used by all tests in this fixture
    // Using unique_ptr ensures proper cleanup
    std::unique_ptr<Database> db;
};

// =============================================================================
// Test: Database Opens Successfully
// =============================================================================

/**
 * @brief Test that database opens successfully with ":memory:"
 *
 * This is a basic sanity check that our in-memory database setup works.
 * If this test fails, all other database tests will likely fail too.
 */
TEST_F(DatabaseTestFixture, OpensSuccessfullyWithInMemoryDatabase) {
    // =========================================================================
    // ARRANGE - Fixture has already opened the database in SetUp()
    // =========================================================================

    // =========================================================================
    // ACT - Check if database is open
    // =========================================================================
    bool isOpen = db->isOpen();

    // =========================================================================
    // ASSERT - Database should be open
    // =========================================================================
    EXPECT_TRUE(isOpen) << "In-memory database should be open after successful open() call";
}

/**
 * @brief Test that closing and checking state works correctly
 */
TEST_F(DatabaseTestFixture, CloseAndCheckState) {
    // =========================================================================
    // ARRANGE - Database is open from SetUp()
    // =========================================================================
    EXPECT_TRUE(db->isOpen());

    // =========================================================================
    // ACT - Close the database
    // =========================================================================
    db->close();

    // =========================================================================
    // ASSERT - Should now be closed
    // =========================================================================
    EXPECT_FALSE(db->isOpen()) << "Database should report closed after close() call";
}

// =============================================================================
// Test: addItem()
// =============================================================================

/**
 * @brief Test that addItem() returns a valid ID for a new item
 *
 * When we add an item, the database should assign it a unique ID.
 * The returned ID should be positive (typically 1 for first item).
 */
TEST_F(DatabaseTestFixture, AddItemReturnsValidId) {
    // =========================================================================
    // ARRANGE - Create a test item
    // =========================================================================
    Item item = createTestItem("New Widget");

    // =========================================================================
    // ACT - Add the item to the database
    // =========================================================================
    int returnedId = db->addItem(item);

    // =========================================================================
    // ASSERT - Should return a valid (positive) ID
    // =========================================================================
    EXPECT_GT(returnedId, 0) << "addItem() should return a positive ID";
}

/**
 * @brief Test that multiple items get unique IDs
 *
 * Each item added should get a unique, incrementing ID.
 */
TEST_F(DatabaseTestFixture, AddMultipleItemsReturnsUniqueIds) {
    // =========================================================================
    // ARRANGE - Create several test items
    // =========================================================================
    Item item1 = createTestItem("Item 1");
    Item item2 = createTestItem("Item 2");
    Item item3 = createTestItem("Item 3");

    // =========================================================================
    // ACT - Add all items
    // =========================================================================
    int id1 = db->addItem(item1);
    int id2 = db->addItem(item2);
    int id3 = db->addItem(item3);

    // =========================================================================
    // ASSERT - All IDs should be valid and unique
    // =========================================================================
    EXPECT_GT(id1, 0);
    EXPECT_GT(id2, 0);
    EXPECT_GT(id3, 0);

    EXPECT_NE(id1, id2) << "Each item should get a unique ID";
    EXPECT_NE(id2, id3) << "Each item should get a unique ID";
    EXPECT_NE(id1, id3) << "Each item should get a unique ID";
}

// =============================================================================
// Test: getItem()
// =============================================================================

/**
 * @brief Test that getItem() retrieves the correct item
 *
 * After adding an item, we should be able to retrieve it by ID
 * and get back the same data we put in.
 */
TEST_F(DatabaseTestFixture, GetItemRetrievesCorrectItem) {
    // =========================================================================
    // ARRANGE - Add an item with known data
    // =========================================================================
    Item originalItem(0, "Retrievable Widget", "Widgets", 25,
                      "A widget for testing retrieval", "Shelf A1");
    int itemId = db->addItem(originalItem);
    ASSERT_GT(itemId, 0) << "Setup failed: could not add item";

    // =========================================================================
    // ACT - Retrieve the item by ID
    // =========================================================================
    std::optional<Item> result = db->getItem(itemId);

    // =========================================================================
    // ASSERT - Item should be found and data should match
    // =========================================================================
    ASSERT_TRUE(result.has_value()) << "getItem() should find the added item";

    Item retrievedItem = result.value();
    EXPECT_EQ(retrievedItem.getId(), itemId);
    EXPECT_EQ(retrievedItem.getName(), "Retrievable Widget");
    EXPECT_EQ(retrievedItem.getCategory(), "Widgets");
    EXPECT_EQ(retrievedItem.getQuantity(), 25);
    EXPECT_EQ(retrievedItem.getDescription(), "A widget for testing retrieval");
    EXPECT_EQ(retrievedItem.getLocation(), "Shelf A1");
}

/**
 * @brief Test that getItem() returns nullopt for non-existent ID
 *
 * When we request an item that doesn't exist, getItem() should
 * return an empty optional, not throw an error.
 */
TEST_F(DatabaseTestFixture, GetItemReturnsNulloptForNonExistentId) {
    // =========================================================================
    // ARRANGE - Use an ID that definitely doesn't exist
    // =========================================================================
    int nonExistentId = 99999;

    // =========================================================================
    // ACT - Try to retrieve non-existent item
    // =========================================================================
    std::optional<Item> result = db->getItem(nonExistentId);

    // =========================================================================
    // ASSERT - Should return empty optional
    // =========================================================================
    EXPECT_FALSE(result.has_value())
        << "getItem() should return nullopt for non-existent ID";
}

// =============================================================================
// Test: updateItem()
// =============================================================================

/**
 * @brief Test that updateItem() modifies the item correctly
 *
 * We add an item, modify it, call updateItem(), then retrieve it
 * to verify the changes were saved.
 */
TEST_F(DatabaseTestFixture, UpdateItemModifiesTheItem) {
    // =========================================================================
    // ARRANGE - Add an item, then modify it
    // =========================================================================
    Item item(0, "Original Name", "Original Category", 10,
              "Original Description", "Original Location");
    int itemId = db->addItem(item);
    ASSERT_GT(itemId, 0) << "Setup failed: could not add item";

    // Create updated version with the assigned ID
    Item updatedItem(itemId, "Updated Name", "Updated Category", 99,
                     "Updated Description", "Updated Location");

    // =========================================================================
    // ACT - Update the item
    // =========================================================================
    bool updateSuccess = db->updateItem(updatedItem);

    // =========================================================================
    // ASSERT - Update should succeed and changes should persist
    // =========================================================================
    EXPECT_TRUE(updateSuccess) << "updateItem() should return true on success";

    // Retrieve and verify the changes
    std::optional<Item> result = db->getItem(itemId);
    ASSERT_TRUE(result.has_value()) << "Item should still exist after update";

    Item retrievedItem = result.value();
    EXPECT_EQ(retrievedItem.getName(), "Updated Name");
    EXPECT_EQ(retrievedItem.getCategory(), "Updated Category");
    EXPECT_EQ(retrievedItem.getQuantity(), 99);
    EXPECT_EQ(retrievedItem.getDescription(), "Updated Description");
    EXPECT_EQ(retrievedItem.getLocation(), "Updated Location");
}

/**
 * @brief Test that updateItem() returns false for non-existent item
 *
 * Attempting to update an item that doesn't exist should fail gracefully.
 */
TEST_F(DatabaseTestFixture, UpdateItemReturnsFalseForNonExistentItem) {
    // =========================================================================
    // ARRANGE - Create an item with a non-existent ID
    // =========================================================================
    Item nonExistentItem(99999, "Ghost Item", "None", 0, "", "");

    // =========================================================================
    // ACT - Try to update non-existent item
    // =========================================================================
    bool result = db->updateItem(nonExistentItem);

    // =========================================================================
    // ASSERT - Should return false
    // =========================================================================
    EXPECT_FALSE(result) << "updateItem() should return false for non-existent item";
}

// =============================================================================
// Test: deleteItem()
// =============================================================================

/**
 * @brief Test that deleteItem() removes the item from the database
 *
 * After deleting an item, it should no longer be retrievable.
 */
TEST_F(DatabaseTestFixture, DeleteItemRemovesTheItem) {
    // =========================================================================
    // ARRANGE - Add an item to delete
    // =========================================================================
    Item item = createTestItem("Item to Delete");
    int itemId = db->addItem(item);
    ASSERT_GT(itemId, 0) << "Setup failed: could not add item";

    // Verify item exists before deletion
    ASSERT_TRUE(db->getItem(itemId).has_value()) << "Item should exist before delete";

    // =========================================================================
    // ACT - Delete the item
    // =========================================================================
    bool deleteSuccess = db->deleteItem(itemId);

    // =========================================================================
    // ASSERT - Delete should succeed and item should be gone
    // =========================================================================
    EXPECT_TRUE(deleteSuccess) << "deleteItem() should return true on success";

    std::optional<Item> result = db->getItem(itemId);
    EXPECT_FALSE(result.has_value())
        << "getItem() should return nullopt after item is deleted";
}

/**
 * @brief Test that deleteItem() returns false for non-existent item
 */
TEST_F(DatabaseTestFixture, DeleteItemReturnsFalseForNonExistentItem) {
    // =========================================================================
    // ARRANGE - Use a non-existent ID
    // =========================================================================
    int nonExistentId = 99999;

    // =========================================================================
    // ACT - Try to delete non-existent item
    // =========================================================================
    bool result = db->deleteItem(nonExistentId);

    // =========================================================================
    // ASSERT - Should return false
    // =========================================================================
    EXPECT_FALSE(result) << "deleteItem() should return false for non-existent item";
}

/**
 * @brief Test that deleting one item doesn't affect others
 *
 * This verifies that delete operations are properly isolated.
 */
TEST_F(DatabaseTestFixture, DeleteItemDoesNotAffectOtherItems) {
    // =========================================================================
    // ARRANGE - Add multiple items
    // =========================================================================
    Item item1 = createTestItem("Item 1");
    Item item2 = createTestItem("Item 2");
    Item item3 = createTestItem("Item 3");

    int id1 = db->addItem(item1);
    int id2 = db->addItem(item2);
    int id3 = db->addItem(item3);

    ASSERT_GT(id1, 0);
    ASSERT_GT(id2, 0);
    ASSERT_GT(id3, 0);

    // =========================================================================
    // ACT - Delete the middle item
    // =========================================================================
    db->deleteItem(id2);

    // =========================================================================
    // ASSERT - Other items should still exist
    // =========================================================================
    EXPECT_TRUE(db->getItem(id1).has_value()) << "Item 1 should still exist";
    EXPECT_FALSE(db->getItem(id2).has_value()) << "Item 2 should be deleted";
    EXPECT_TRUE(db->getItem(id3).has_value()) << "Item 3 should still exist";
}

// =============================================================================
// Test: getAllItems()
// =============================================================================

/**
 * @brief Test that getAllItems() returns all items in the database
 *
 * After adding several items, getAllItems() should return all of them.
 */
TEST_F(DatabaseTestFixture, GetAllItemsReturnsAllItems) {
    // =========================================================================
    // ARRANGE - Add several items
    // =========================================================================
    db->addItem(createTestItem("Item A"));
    db->addItem(createTestItem("Item B"));
    db->addItem(createTestItem("Item C"));

    // =========================================================================
    // ACT - Get all items
    // =========================================================================
    QList<Item> allItems = db->getAllItems();

    // =========================================================================
    // ASSERT - Should return all three items
    // =========================================================================
    EXPECT_EQ(allItems.size(), 3) << "Should return all 3 added items";
}

/**
 * @brief Test that getAllItems() returns empty list for empty database
 */
TEST_F(DatabaseTestFixture, GetAllItemsReturnsEmptyListForEmptyDatabase) {
    // =========================================================================
    // ARRANGE - Database is empty (nothing added in this test)
    // =========================================================================

    // =========================================================================
    // ACT - Get all items
    // =========================================================================
    QList<Item> allItems = db->getAllItems();

    // =========================================================================
    // ASSERT - Should return empty list
    // =========================================================================
    EXPECT_TRUE(allItems.isEmpty()) << "Empty database should return empty list";
}

// =============================================================================
// Test: searchItems()
// =============================================================================

/**
 * @brief Test that searchItems() finds matching items
 *
 * Search should find items where the query matches name or description.
 */
TEST_F(DatabaseTestFixture, SearchItemsFindsMatchingItems) {
    // =========================================================================
    // ARRANGE - Add items with distinct names
    // =========================================================================
    Item widget(0, "Blue Widget", "Widgets", 10, "A blue colored widget", "A1");
    Item gadget(0, "Red Gadget", "Gadgets", 5, "A red gadget device", "B2");
    Item anotherWidget(0, "Green Widget", "Widgets", 15, "A green widget", "C3");

    db->addItem(widget);
    db->addItem(gadget);
    db->addItem(anotherWidget);

    // =========================================================================
    // ACT - Search for "Widget"
    // =========================================================================
    QList<Item> results = db->searchItems("Widget");

    // =========================================================================
    // ASSERT - Should find the two widgets
    // =========================================================================
    EXPECT_EQ(results.size(), 2) << "Search for 'Widget' should find 2 items";

    // Verify correct items were found (by checking names contain "Widget")
    for (const Item& item : results) {
        bool nameContainsWidget = item.getName().contains("Widget", Qt::CaseInsensitive);
        bool descContainsWidget = item.getDescription().contains("Widget", Qt::CaseInsensitive);
        EXPECT_TRUE(nameContainsWidget || descContainsWidget)
            << "Search result should match the query";
    }
}

/**
 * @brief Test that searchItems() is case-insensitive
 */
TEST_F(DatabaseTestFixture, SearchItemsIsCaseInsensitive) {
    // =========================================================================
    // ARRANGE - Add an item
    // =========================================================================
    Item item(0, "TestItem", "Category", 1, "Description", "Location");
    db->addItem(item);

    // =========================================================================
    // ACT - Search with different cases
    // =========================================================================
    QList<Item> lowerResult = db->searchItems("testitem");
    QList<Item> upperResult = db->searchItems("TESTITEM");
    QList<Item> mixedResult = db->searchItems("TeStItEm");

    // =========================================================================
    // ASSERT - All searches should find the item
    // =========================================================================
    EXPECT_EQ(lowerResult.size(), 1) << "Lowercase search should find item";
    EXPECT_EQ(upperResult.size(), 1) << "Uppercase search should find item";
    EXPECT_EQ(mixedResult.size(), 1) << "Mixed case search should find item";
}

/**
 * @brief Test that searchItems() returns empty list for no matches
 */
TEST_F(DatabaseTestFixture, SearchItemsReturnsEmptyForNoMatches) {
    // =========================================================================
    // ARRANGE - Add an item that won't match our search
    // =========================================================================
    Item item = createTestItem("Widget");
    db->addItem(item);

    // =========================================================================
    // ACT - Search for something that doesn't exist
    // =========================================================================
    QList<Item> results = db->searchItems("ZZZZNONEXISTENT");

    // =========================================================================
    // ASSERT - Should return empty list
    // =========================================================================
    EXPECT_TRUE(results.isEmpty())
        << "Search with no matches should return empty list";
}

/**
 * @brief Test that searchItems() finds matches in description
 */
TEST_F(DatabaseTestFixture, SearchItemsFindsMatchesInDescription) {
    // =========================================================================
    // ARRANGE - Add item with keyword only in description
    // =========================================================================
    Item item(0, "Product", "Category", 1,
              "Contains the keyword UNIQUE_SEARCH_TERM here", "Location");
    db->addItem(item);

    // =========================================================================
    // ACT - Search for the keyword in description
    // =========================================================================
    QList<Item> results = db->searchItems("UNIQUE_SEARCH_TERM");

    // =========================================================================
    // ASSERT - Should find the item
    // =========================================================================
    EXPECT_EQ(results.size(), 1)
        << "Search should find matches in description, not just name";
}

// =============================================================================
// Test: getCategories()
// =============================================================================

/**
 * @brief Test that getCategories() returns unique categories
 *
 * Even if multiple items share a category, it should only appear once.
 */
TEST_F(DatabaseTestFixture, GetCategoriesReturnsUniqueCategories) {
    // =========================================================================
    // ARRANGE - Add items with some duplicate categories
    // =========================================================================
    Item item1(0, "Item 1", "Electronics", 10, "", "");
    Item item2(0, "Item 2", "Electronics", 5, "", "");  // Duplicate category
    Item item3(0, "Item 3", "Office Supplies", 20, "", "");
    Item item4(0, "Item 4", "Tools", 15, "", "");

    db->addItem(item1);
    db->addItem(item2);
    db->addItem(item3);
    db->addItem(item4);

    // =========================================================================
    // ACT - Get categories
    // =========================================================================
    QStringList categories = db->getCategories();

    // =========================================================================
    // ASSERT - Should have 3 unique categories
    // =========================================================================
    EXPECT_EQ(categories.size(), 3) << "Should return 3 unique categories";

    // Verify each expected category is present
    EXPECT_TRUE(categories.contains("Electronics"));
    EXPECT_TRUE(categories.contains("Office Supplies"));
    EXPECT_TRUE(categories.contains("Tools"));
}

/**
 * @brief Test that getCategories() returns empty list for empty database
 */
TEST_F(DatabaseTestFixture, GetCategoriesReturnsEmptyForEmptyDatabase) {
    // =========================================================================
    // ARRANGE - Empty database
    // =========================================================================

    // =========================================================================
    // ACT - Get categories
    // =========================================================================
    QStringList categories = db->getCategories();

    // =========================================================================
    // ASSERT - Should be empty
    // =========================================================================
    EXPECT_TRUE(categories.isEmpty())
        << "Empty database should return empty category list";
}

// =============================================================================
// Additional Integration Tests
// =============================================================================

/**
 * @brief Test the full CRUD lifecycle of an item
 *
 * This is an "integration test" that verifies all CRUD operations
 * work together correctly on a single item.
 */
TEST_F(DatabaseTestFixture, FullCRUDLifecycle) {
    // =========================================================================
    // CREATE - Add a new item
    // =========================================================================
    Item newItem(0, "Lifecycle Item", "Test", 100, "Created for lifecycle test", "Lab");
    int itemId = db->addItem(newItem);
    ASSERT_GT(itemId, 0) << "CREATE: addItem should return valid ID";

    // =========================================================================
    // READ - Retrieve and verify
    // =========================================================================
    std::optional<Item> readResult = db->getItem(itemId);
    ASSERT_TRUE(readResult.has_value()) << "READ: getItem should find the item";
    EXPECT_EQ(readResult->getName(), "Lifecycle Item");

    // =========================================================================
    // UPDATE - Modify the item
    // =========================================================================
    Item updatedItem(itemId, "Updated Lifecycle Item", "Updated Test", 200,
                     "Updated description", "New Lab");
    bool updateSuccess = db->updateItem(updatedItem);
    ASSERT_TRUE(updateSuccess) << "UPDATE: updateItem should succeed";

    // Verify update
    readResult = db->getItem(itemId);
    ASSERT_TRUE(readResult.has_value());
    EXPECT_EQ(readResult->getName(), "Updated Lifecycle Item");
    EXPECT_EQ(readResult->getQuantity(), 200);

    // =========================================================================
    // DELETE - Remove the item
    // =========================================================================
    bool deleteSuccess = db->deleteItem(itemId);
    ASSERT_TRUE(deleteSuccess) << "DELETE: deleteItem should succeed";

    // Verify deletion
    readResult = db->getItem(itemId);
    EXPECT_FALSE(readResult.has_value()) << "DELETE: Item should no longer exist";
}

/**
 * @brief Test that database handles special characters in data
 *
 * SQL injection and special character handling is critical for security.
 */
TEST_F(DatabaseTestFixture, HandlesSpecialCharactersInData) {
    // =========================================================================
    // ARRANGE - Create item with potentially dangerous characters
    // =========================================================================
    // These characters could cause SQL injection if not properly escaped
    Item item(0,
              "Item with 'quotes' and \"double quotes\"",
              "Category; DROP TABLE items; --",  // SQL injection attempt
              1,
              "Description with\nnewlines\tand\ttabs",
              "Location with / \\ special chars");

    // =========================================================================
    // ACT - Add and retrieve
    // =========================================================================
    int itemId = db->addItem(item);
    ASSERT_GT(itemId, 0) << "Should handle special characters in addItem";

    std::optional<Item> result = db->getItem(itemId);

    // =========================================================================
    // ASSERT - Data should be preserved exactly
    // =========================================================================
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->getName(), "Item with 'quotes' and \"double quotes\"");
    EXPECT_EQ(result->getCategory(), "Category; DROP TABLE items; --");
    EXPECT_TRUE(result->getDescription().contains("\n"));
}

/**
 * @brief Test database with many items (performance sanity check)
 *
 * This isn't a rigorous performance test, but it verifies the database
 * handles a reasonable number of items.
 */
TEST_F(DatabaseTestFixture, HandlesManyItems) {
    // =========================================================================
    // ARRANGE & ACT - Add 100 items
    // =========================================================================
    const int numItems = 100;
    for (int i = 0; i < numItems; ++i) {
        Item item(0, QString("Item %1").arg(i), "Bulk", i, "", "");
        int id = db->addItem(item);
        ASSERT_GT(id, 0) << "Failed to add item " << i;
    }

    // =========================================================================
    // ASSERT - Verify all items were added
    // =========================================================================
    QList<Item> allItems = db->getAllItems();
    EXPECT_EQ(allItems.size(), numItems)
        << "Database should contain all " << numItems << " items";
}
