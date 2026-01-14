# ==============================================================================
# tests/CMakeLists.txt - Unit Test Configuration
# ==============================================================================
# This file configures the unit tests using Google Test framework.
# Tests are kept separate from the main application for clean organization.
# ==============================================================================

# ------------------------------------------------------------------------------
# SECTION 1: Test Source Files
# ------------------------------------------------------------------------------
# List your test files here. Each test file typically tests one class/module.
# Google Test uses TEST() and TEST_F() macros to define individual tests.
set(TEST_SOURCES
    test_example.cpp
    test_item.cpp
    test_database.cpp
)

# ------------------------------------------------------------------------------
# SECTION 1.1: Source Files Under Test
# ------------------------------------------------------------------------------
# Include the actual source files we're testing.
# These contain the implementation of the classes we want to test.
set(SRC_UNDER_TEST
    ${CMAKE_SOURCE_DIR}/src/item.cpp
    ${CMAKE_SOURCE_DIR}/src/database.cpp
)

# ------------------------------------------------------------------------------
# SECTION 2: Create Test Executable
# ------------------------------------------------------------------------------
# Create a separate executable for running tests.
# This includes both test files and the source files being tested.
add_executable(InventoryManagerTests
    ${TEST_SOURCES}
    ${SRC_UNDER_TEST}
)

# ------------------------------------------------------------------------------
# SECTION 3: Link Test Dependencies
# ------------------------------------------------------------------------------
# Link Google Test libraries:
#   - GTest::gtest: Core Google Test library
#   - GTest::gtest_main: Provides a main() function so you don't have to write one
#
# Also link Qt6 libraries needed by Item and Database classes:
#   - Qt6::Core: QString, QDateTime, QJsonObject, etc.
#   - Qt6::Sql: QSqlDatabase, QSqlQuery for database operations
target_link_libraries(InventoryManagerTests
    PRIVATE
        GTest::gtest
        GTest::gtest_main
        Qt6::Core
        Qt6::Sql
)

# ------------------------------------------------------------------------------
# SECTION 4: Register Tests with CTest
# ------------------------------------------------------------------------------
# include(GoogleTest) gives us the gtest_discover_tests() function.
# gtest_discover_tests() automatically finds all TEST() macros in your code
# and registers them with CTest. This means 'ctest' will run all your tests.
include(GoogleTest)
gtest_discover_tests(InventoryManagerTests)

# ------------------------------------------------------------------------------
# Build Information
# ------------------------------------------------------------------------------
message(STATUS "Configured InventoryManagerTests")
