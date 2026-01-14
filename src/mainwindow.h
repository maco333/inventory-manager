/**
 * @file mainwindow.h
 * @brief Main window class for the Inventory Manager application
 *
 * =============================================================================
 * EDUCATIONAL NOTES: Qt's Signal/Slot Mechanism
 * =============================================================================
 *
 * Qt's signal/slot mechanism is a type-safe way to communicate between objects:
 *
 * 1. WHAT ARE SIGNALS AND SLOTS?
 *    - SIGNALS: Notifications that something happened (e.g., button clicked)
 *    - SLOTS: Functions that respond to signals (e.g., save the data)
 *    - You "connect" signals to slots to define application behavior
 *
 * 2. HOW DOES IT WORK?
 *    - When a signal is emitted, Qt looks up all connected slots
 *    - Each connected slot is called with the signal's parameters
 *    - This happens at runtime, not compile time (dynamic dispatch)
 *
 * 3. WHY USE SIGNALS/SLOTS?
 *    - LOOSE COUPLING: Objects don't need to know about each other
 *    - TYPE SAFETY: Compiler checks that signal/slot signatures match
 *    - FLEXIBILITY: One signal can connect to many slots (and vice versa)
 *    - THREAD SAFETY: Qt handles cross-thread signal delivery automatically
 *
 * 4. EXAMPLE:
 *    @code
 *    // When the button is clicked, call our save function
 *    connect(saveButton, &QPushButton::clicked,
 *            this, &MainWindow::onSaveClicked);
 *    @endcode
 *
 * =============================================================================
 * EDUCATIONAL NOTES: The Q_OBJECT Macro and MOC
 * =============================================================================
 *
 * The Q_OBJECT macro is REQUIRED in any class that uses signals/slots:
 *
 * 1. WHAT DOES Q_OBJECT DO?
 *    - Enables signals and slots in this class
 *    - Enables Qt's property system (Q_PROPERTY)
 *    - Enables runtime type information (qobject_cast)
 *    - Enables dynamic property system
 *
 * 2. WHAT IS MOC (Meta-Object Compiler)?
 *    - MOC is a code generator that runs before the regular C++ compiler
 *    - It reads header files looking for Q_OBJECT macros
 *    - It generates additional C++ code (moc_*.cpp files)
 *    - This generated code implements the signal/slot machinery
 *
 * 3. BUILD INTEGRATION
 *    - CMake with CMAKE_AUTOMOC=ON runs MOC automatically
 *    - MOC-generated files are compiled and linked automatically
 *    - If you forget Q_OBJECT, you'll get linker errors about "vtable"
 *
 * 4. IMPORTANT RULES
 *    - Q_OBJECT must be the FIRST thing in the class (after { )
 *    - The class MUST inherit from QObject (directly or indirectly)
 *    - If you add/remove Q_OBJECT, you must rebuild (delete build folder)
 *
 * =============================================================================
 * EDUCATIONAL NOTES: Parent-Child Ownership in Qt
 * =============================================================================
 *
 * Qt uses a parent-child ownership model for memory management:
 *
 * 1. THE OWNERSHIP RULE
 *    - Every QObject can have a parent and children
 *    - When a parent is destroyed, it automatically deletes all children
 *    - This creates a tree of objects with automatic cleanup
 *
 * 2. HOW TO SET PARENTS
 *    - Pass parent in constructor: new QLabel("Text", parentWidget);
 *    - Call setParent(): widget->setParent(parentWidget);
 *    - Use layouts: adding widget to layout sets parent automatically
 *
 * 3. WHY THIS MATTERS
 *    - No memory leaks: children are cleaned up automatically
 *    - No dangling pointers: Qt handles destruction order
 *    - Simplified code: no need for manual delete calls
 *
 * 4. EXAMPLE IN THIS FILE
 *    @code
 *    // m_tableWidget's parent is the central widget
 *    // When MainWindow is destroyed:
 *    // 1. MainWindow destructor runs
 *    // 2. Qt deletes central widget (child of MainWindow)
 *    // 3. Central widget deletes m_tableWidget (its child)
 *    // Result: No memory leaks, no manual delete needed!
 *    @endcode
 *
 * 5. EXCEPTION: Non-QObject members
 *    - Database* m_database is NOT a QObject
 *    - We must delete it manually in our destructor
 *    - Alternatively, use smart pointers (std::unique_ptr)
 *
 * =============================================================================
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>

// Forward declarations - tell compiler these classes exist without including headers
// This speeds up compilation and reduces dependencies
class QTableWidget;
class QLineEdit;
class QToolBar;
class QAction;
class Database;
class Item;

/**
 * @class MainWindow
 * @brief The main application window for the Inventory Manager
 *
 * MainWindow is the central hub of the application. It:
 * - Displays the inventory in a table view
 * - Provides toolbar actions for add/edit/delete operations
 * - Offers search functionality to filter items
 * - Manages the database connection lifecycle
 *
 * Architecture:
 * - MainWindow OWNS the Database (creates and destroys it)
 * - MainWindow creates all UI components (Qt's parent-child system manages them)
 * - Slots respond to user actions and update the UI accordingly
 */
class MainWindow : public QMainWindow
{
    // Q_OBJECT macro - MUST be first thing in class body
    // Enables signals/slots, properties, and other Qt meta-object features
    // Without this, you'll get cryptic linker errors!
    Q_OBJECT

public:
    /**
     * @brief Constructs the main window
     *
     * This constructor:
     * 1. Creates the Database instance
     * 2. Sets up all UI components
     * 3. Connects signals to slots
     * 4. Loads initial data from the database
     *
     * @param parent Optional parent widget (usually nullptr for main windows)
     */
    explicit MainWindow(QWidget *parent = nullptr);

    /**
     * @brief Destructor - cleans up owned resources
     *
     * The destructor:
     * - Deletes m_database (we own it, must clean up)
     * - Qt automatically deletes child widgets (m_tableWidget, etc.)
     */
    ~MainWindow() override;

private slots:
    // =========================================================================
    // SLOTS - Functions that respond to signals
    // =========================================================================
    // The 'slots' keyword is recognized by MOC and allows these functions
    // to be connected to signals. They can also be called like normal functions.
    // =========================================================================

    /**
     * @brief Slot: Opens dialog to add a new item
     *
     * Connected to: Add action triggered signal
     * Actions:
     * 1. Show input dialog (will be ItemDialog in future)
     * 2. Create new Item with user input
     * 3. Save to database
     * 4. Refresh table to show new item
     */
    void onAddItem();

    /**
     * @brief Slot: Opens dialog to edit the selected item
     *
     * Connected to: Edit action triggered signal
     * Prerequisites: An item must be selected in the table
     * Actions:
     * 1. Get selected item ID
     * 2. Load item from database
     * 3. Show edit dialog with current values
     * 4. Save changes to database
     * 5. Refresh table to show updated item
     */
    void onEditItem();

    /**
     * @brief Slot: Deletes the selected item after confirmation
     *
     * Connected to: Delete action triggered signal
     * Prerequisites: An item must be selected in the table
     * Actions:
     * 1. Get selected item ID
     * 2. Show confirmation dialog
     * 3. Delete from database if confirmed
     * 4. Refresh table to remove deleted item
     */
    void onDeleteItem();

    /**
     * @brief Slot: Filters the table based on search text
     *
     * Connected to: Search line edit textChanged signal
     * This slot is called every time the user types in the search box.
     *
     * @param text The current search query
     */
    void onSearchChanged(const QString& text);

    /**
     * @brief Slot: Updates UI based on table selection
     *
     * Connected to: Table widget selectionChanged signal
     * Actions:
     * - Enable/disable edit and delete actions based on selection
     * - An item must be selected for edit/delete to be enabled
     */
    void onTableSelectionChanged();

private:
    // =========================================================================
    // PRIVATE METHODS - Internal helper functions
    // =========================================================================

    /**
     * @brief Sets up the main UI components
     *
     * Creates:
     * - Central widget with vertical layout
     * - Search line edit at the top
     * - Table widget showing inventory items
     */
    void setupUi();

    /**
     * @brief Sets up the toolbar with actions
     *
     * Creates:
     * - Main toolbar
     * - Add, Edit, Delete actions with icons
     * - Connects action signals to slots
     */
    void setupToolBar();

    /**
     * @brief Refreshes the table with all items from database
     *
     * Convenience method that fetches all items and calls loadItems().
     * Called after any data modification operation.
     */
    void refreshTable();

    /**
     * @brief Populates the table widget with items
     *
     * Clears the current table contents and fills it with the provided items.
     * Sets up columns for: ID, Name, Category, Quantity, Location
     *
     * @param items The list of items to display
     */
    void loadItems(const QList<Item>& items);

    /**
     * @brief Gets the ID of the currently selected item
     *
     * Examines the table selection and returns the item ID.
     *
     * @return The selected item's ID, or -1 if no item is selected
     */
    int getSelectedItemId() const;

    // =========================================================================
    // PRIVATE MEMBER VARIABLES
    // =========================================================================
    // Naming convention: m_ prefix indicates member variables
    // Pointer members: Qt widgets use raw pointers with parent-child ownership
    // =========================================================================

    /**
     * @brief Database connection (OWNED by MainWindow)
     *
     * We create this in the constructor and delete it in the destructor.
     * Database is not a QObject, so Qt's parent-child system doesn't apply.
     */
    Database* m_database;

    /**
     * @brief Table widget displaying inventory items
     *
     * Parent: central widget (Qt manages lifetime)
     * Shows columns: ID, Name, Category, Quantity, Location
     */
    QTableWidget* m_tableWidget;

    /**
     * @brief Search/filter input field
     *
     * Parent: central widget (Qt manages lifetime)
     * Connected to onSearchChanged() slot
     */
    QLineEdit* m_searchEdit;

    /**
     * @brief Main toolbar containing action buttons
     *
     * Parent: MainWindow (Qt manages lifetime)
     * Contains: Add, Edit, Delete actions
     */
    QToolBar* m_toolBar;

    /**
     * @brief Action to add a new inventory item
     *
     * Parent: toolbar (Qt manages lifetime)
     * Connected to onAddItem() slot
     */
    QAction* m_addAction;

    /**
     * @brief Action to edit the selected item
     *
     * Parent: toolbar (Qt manages lifetime)
     * Connected to onEditItem() slot
     * Disabled when no item is selected
     */
    QAction* m_editAction;

    /**
     * @brief Action to delete the selected item
     *
     * Parent: toolbar (Qt manages lifetime)
     * Connected to onDeleteItem() slot
     * Disabled when no item is selected
     */
    QAction* m_deleteAction;
};

#endif // MAINWINDOW_H
