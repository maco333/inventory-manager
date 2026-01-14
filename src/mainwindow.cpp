/**
 * @file mainwindow.cpp
 * @brief Implementation of the MainWindow class
 *
 * This file contains all the implementation details for the main window,
 * including UI setup, signal/slot connections, and database interactions.
 */

#include "mainwindow.h"
#include "database.h"
#include "item.h"
#include "itemdialog.h"

#include <QTableWidget>
#include <QLineEdit>
#include <QToolBar>
#include <QAction>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QCoreApplication>
#include <QDir>

// =============================================================================
// CONSTRUCTOR & DESTRUCTOR
// =============================================================================

/**
 * @brief Constructs the MainWindow
 *
 * The constructor follows a clear initialization pattern:
 * 1. Initialize all pointers to nullptr (safety)
 * 2. Create the database connection
 * 3. Set up the user interface
 * 4. Load initial data
 *
 * @param parent Optional parent widget (typically nullptr for top-level windows)
 */
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)  // Call base class constructor
    , m_database(nullptr)  // Initialize all pointers to nullptr first
    , m_tableWidget(nullptr)
    , m_searchEdit(nullptr)
    , m_toolBar(nullptr)
    , m_addAction(nullptr)
    , m_editAction(nullptr)
    , m_deleteAction(nullptr)
{
    // -------------------------------------------------------------------------
    // Step 1: Set up the database
    // -------------------------------------------------------------------------
    // We store the database file relative to the executable location.
    // QCoreApplication::applicationDirPath() returns the folder containing the .exe
    // This ensures the database is always found regardless of working directory.

    QString dbPath = QCoreApplication::applicationDirPath() + "/data/inventory.db";

    // Ensure the data directory exists
    QDir dataDir(QCoreApplication::applicationDirPath() + "/data");
    if (!dataDir.exists()) {
        dataDir.mkpath(".");  // Create the directory (and any parent directories)
    }

    m_database = new Database(dbPath);

    // Open the database connection
    if (!m_database->open()) {
        // Show error message if database fails to open
        // Note: We still continue so the UI is visible, but operations will fail
        QMessageBox::critical(this, tr("Database Error"),
            tr("Failed to open the database at:\n%1\n\nThe application may not function correctly.")
            .arg(dbPath));
    }

    // -------------------------------------------------------------------------
    // Step 2: Set up the user interface
    // -------------------------------------------------------------------------
    setupUi();
    setupToolBar();

    // -------------------------------------------------------------------------
    // Step 3: Configure window properties
    // -------------------------------------------------------------------------
    setWindowTitle(tr("Inventory Manager"));
    resize(900, 600);  // Default size, user can resize

    // -------------------------------------------------------------------------
    // Step 4: Load initial data
    // -------------------------------------------------------------------------
    refreshTable();

    // Initially disable edit/delete since nothing is selected
    onTableSelectionChanged();
}

/**
 * @brief Destructor - cleans up owned resources
 *
 * We only need to delete m_database because:
 * - It's not a QObject (no parent-child ownership)
 * - We created it with 'new' so we must 'delete' it
 *
 * All other members (m_tableWidget, m_toolBar, etc.) are QObjects
 * with MainWindow or its children as parents, so Qt deletes them automatically.
 */
MainWindow::~MainWindow()
{
    // Close and delete the database
    // Safe to delete nullptr, so no check needed
    delete m_database;
    m_database = nullptr;  // Good practice: prevent dangling pointer access
}

// =============================================================================
// UI SETUP METHODS
// =============================================================================

/**
 * @brief Sets up the main user interface components
 *
 * Creates the following UI structure:
 * - Central Widget (QWidget)
 *   - Vertical Layout (QVBoxLayout)
 *     - Search Edit (QLineEdit) - for filtering items
 *     - Table Widget (QTableWidget) - displays inventory items
 */
void MainWindow::setupUi()
{
    // -------------------------------------------------------------------------
    // Create the central widget
    // -------------------------------------------------------------------------
    // QMainWindow requires a central widget - it's the main content area.
    // We pass 'this' (the MainWindow) as the parent, establishing ownership.

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);  // Tell QMainWindow to use this widget

    // -------------------------------------------------------------------------
    // Create the layout
    // -------------------------------------------------------------------------
    // QVBoxLayout arranges widgets vertically (V = Vertical)
    // Passing centralWidget to the constructor sets it as the layout's parent
    // AND automatically calls centralWidget->setLayout(layout)

    QVBoxLayout* layout = new QVBoxLayout(centralWidget);
    layout->setContentsMargins(10, 10, 10, 10);  // Add some padding around edges
    layout->setSpacing(10);  // Space between widgets

    // -------------------------------------------------------------------------
    // Create the search field
    // -------------------------------------------------------------------------
    // QLineEdit is a single-line text input widget

    m_searchEdit = new QLineEdit(centralWidget);
    m_searchEdit->setPlaceholderText(tr("Search items by name or description..."));
    m_searchEdit->setClearButtonEnabled(true);  // Shows X button to clear text
    layout->addWidget(m_searchEdit);

    // -------------------------------------------------------------------------
    // Connect search field to search slot
    // -------------------------------------------------------------------------
    // SIGNAL/SLOT CONNECTION EXPLAINED:
    // - When user types in m_searchEdit, it emits the textChanged(QString) signal
    // - We connect this signal to our onSearchChanged slot
    // - The QString parameter (the new text) is automatically passed to the slot
    //
    // Modern Qt5/6 syntax uses function pointers for type-safe connections:
    // - &QLineEdit::textChanged is a pointer to the signal
    // - &MainWindow::onSearchChanged is a pointer to our slot
    // - The compiler verifies the signatures match at compile time!

    connect(m_searchEdit, &QLineEdit::textChanged,
            this, &MainWindow::onSearchChanged);

    // -------------------------------------------------------------------------
    // Create the table widget
    // -------------------------------------------------------------------------
    // QTableWidget provides a table view with editable cells
    // We'll make it read-only since editing is done through dialogs

    m_tableWidget = new QTableWidget(centralWidget);

    // Set up columns
    m_tableWidget->setColumnCount(5);
    m_tableWidget->setHorizontalHeaderLabels({
        tr("ID"), tr("Name"), tr("Category"), tr("Quantity"), tr("Location")
    });

    // Configure table behavior
    m_tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);  // Select entire rows
    m_tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);  // One row at a time
    m_tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);   // Read-only
    m_tableWidget->setAlternatingRowColors(true);  // Easier to read
    m_tableWidget->setSortingEnabled(true);  // Allow sorting by clicking headers

    // Configure column sizing
    QHeaderView* header = m_tableWidget->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);  // ID column
    header->setSectionResizeMode(1, QHeaderView::Stretch);           // Name stretches
    header->setSectionResizeMode(2, QHeaderView::ResizeToContents);  // Category
    header->setSectionResizeMode(3, QHeaderView::ResizeToContents);  // Quantity
    header->setSectionResizeMode(4, QHeaderView::Stretch);           // Location stretches

    // Hide the vertical header (row numbers) - we have ID column
    m_tableWidget->verticalHeader()->hide();

    layout->addWidget(m_tableWidget);

    // -------------------------------------------------------------------------
    // Connect table selection changes to our slot
    // -------------------------------------------------------------------------
    // When the user selects a different row (or deselects), update UI state
    // We use itemSelectionChanged which fires when selection changes

    connect(m_tableWidget, &QTableWidget::itemSelectionChanged,
            this, &MainWindow::onTableSelectionChanged);

    // -------------------------------------------------------------------------
    // Double-click to edit
    // -------------------------------------------------------------------------
    // Common UX pattern: double-clicking an item opens it for editing

    connect(m_tableWidget, &QTableWidget::itemDoubleClicked,
            this, &MainWindow::onEditItem);
}

/**
 * @brief Sets up the toolbar with action buttons
 *
 * Creates a toolbar with Add, Edit, and Delete actions.
 * Each action has:
 * - An icon (using Qt's built-in standard icons)
 * - Text description
 * - Keyboard shortcut
 * - Connection to the appropriate slot
 */
void MainWindow::setupToolBar()
{
    // -------------------------------------------------------------------------
    // Create the toolbar
    // -------------------------------------------------------------------------
    // addToolBar() creates a toolbar AND adds it to the MainWindow
    // The string parameter becomes the toolbar's window title (visible if detached)

    m_toolBar = addToolBar(tr("Main Toolbar"));
    m_toolBar->setMovable(false);  // Prevent user from moving/detaching toolbar
    m_toolBar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);  // Show text next to icons

    // -------------------------------------------------------------------------
    // Create the Add action
    // -------------------------------------------------------------------------
    // QAction represents a command that can appear in menus, toolbars, etc.
    // Using standard icons ensures consistency with the operating system's look

    m_addAction = new QAction(
        style()->standardIcon(QStyle::SP_FileDialogNewFolder),  // Standard "new" icon
        tr("Add Item"),
        this  // Parent is MainWindow
    );
    m_addAction->setShortcut(QKeySequence::New);  // Ctrl+N on most platforms
    m_addAction->setStatusTip(tr("Add a new inventory item"));

    // Connect action to slot
    // When action is triggered (clicked or shortcut pressed), call onAddItem()
    connect(m_addAction, &QAction::triggered, this, &MainWindow::onAddItem);

    m_toolBar->addAction(m_addAction);

    // -------------------------------------------------------------------------
    // Create the Edit action
    // -------------------------------------------------------------------------
    m_editAction = new QAction(
        style()->standardIcon(QStyle::SP_FileDialogDetailedView),  // Edit-like icon
        tr("Edit Item"),
        this
    );
    m_editAction->setShortcut(QKeySequence(Qt::Key_Return));  // Enter key
    m_editAction->setStatusTip(tr("Edit the selected inventory item"));
    m_editAction->setEnabled(false);  // Disabled until an item is selected

    connect(m_editAction, &QAction::triggered, this, &MainWindow::onEditItem);

    m_toolBar->addAction(m_editAction);

    // -------------------------------------------------------------------------
    // Create the Delete action
    // -------------------------------------------------------------------------
    m_deleteAction = new QAction(
        style()->standardIcon(QStyle::SP_TrashIcon),  // Trash/delete icon
        tr("Delete Item"),
        this
    );
    m_deleteAction->setShortcut(QKeySequence::Delete);  // Delete key
    m_deleteAction->setStatusTip(tr("Delete the selected inventory item"));
    m_deleteAction->setEnabled(false);  // Disabled until an item is selected

    connect(m_deleteAction, &QAction::triggered, this, &MainWindow::onDeleteItem);

    m_toolBar->addAction(m_deleteAction);

    // -------------------------------------------------------------------------
    // Add separator and stretch to push future items to the right
    // -------------------------------------------------------------------------
    m_toolBar->addSeparator();
}

// =============================================================================
// DATA LOADING METHODS
// =============================================================================

/**
 * @brief Refreshes the table with current database contents
 *
 * This is a convenience method that:
 * 1. Fetches all items from the database
 * 2. Passes them to loadItems() for display
 *
 * Called after any operation that modifies the database.
 */
void MainWindow::refreshTable()
{
    // Check if search filter is active
    QString searchText = m_searchEdit ? m_searchEdit->text().trimmed() : QString();

    QList<Item> items;
    if (searchText.isEmpty()) {
        // No search filter - show all items
        items = m_database->getAllItems();
    } else {
        // Search filter active - show matching items
        items = m_database->searchItems(searchText);
    }

    loadItems(items);
}

/**
 * @brief Loads a list of items into the table widget
 *
 * This method:
 * 1. Clears all existing rows
 * 2. Creates a row for each item
 * 3. Populates cells with item data
 *
 * @param items The items to display in the table
 */
void MainWindow::loadItems(const QList<Item>& items)
{
    // -------------------------------------------------------------------------
    // Disable sorting while populating
    // -------------------------------------------------------------------------
    // This prevents the table from re-sorting after each row insertion,
    // which would be slow and cause visual flickering

    m_tableWidget->setSortingEnabled(false);

    // -------------------------------------------------------------------------
    // Clear existing content
    // -------------------------------------------------------------------------
    // setRowCount(0) removes all rows but keeps column headers

    m_tableWidget->setRowCount(0);

    // -------------------------------------------------------------------------
    // Add each item as a row
    // -------------------------------------------------------------------------
    for (const Item& item : items) {
        int row = m_tableWidget->rowCount();
        m_tableWidget->insertRow(row);

        // ID column - stored as data for later retrieval
        QTableWidgetItem* idItem = new QTableWidgetItem(QString::number(item.getId()));
        idItem->setData(Qt::UserRole, item.getId());  // Store actual int for sorting
        m_tableWidget->setItem(row, 0, idItem);

        // Name column
        m_tableWidget->setItem(row, 1, new QTableWidgetItem(item.getName()));

        // Category column
        m_tableWidget->setItem(row, 2, new QTableWidgetItem(item.getCategory()));

        // Quantity column - right-aligned for numbers
        QTableWidgetItem* qtyItem = new QTableWidgetItem(QString::number(item.getQuantity()));
        qtyItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        qtyItem->setData(Qt::UserRole, item.getQuantity());  // Store int for sorting
        m_tableWidget->setItem(row, 3, qtyItem);

        // Location column
        m_tableWidget->setItem(row, 4, new QTableWidgetItem(item.getLocation()));
    }

    // -------------------------------------------------------------------------
    // Re-enable sorting
    // -------------------------------------------------------------------------
    m_tableWidget->setSortingEnabled(true);
}

/**
 * @brief Gets the ID of the currently selected item
 *
 * Examines the table's selection and extracts the item ID from the first column.
 *
 * @return The selected item's ID, or -1 if nothing is selected
 */
int MainWindow::getSelectedItemId() const
{
    // Get selected rows (we configured single selection, so at most one)
    QList<QTableWidgetItem*> selectedItems = m_tableWidget->selectedItems();

    if (selectedItems.isEmpty()) {
        return -1;  // Nothing selected
    }

    // Get the row of the first selected item
    int row = selectedItems.first()->row();

    // Get the ID from the first column (index 0)
    QTableWidgetItem* idItem = m_tableWidget->item(row, 0);
    if (!idItem) {
        return -1;  // Shouldn't happen, but be safe
    }

    // Return the ID stored in UserRole (as int, not string)
    return idItem->data(Qt::UserRole).toInt();
}

// =============================================================================
// SLOT IMPLEMENTATIONS
// =============================================================================

/**
 * @brief Handles the "Add Item" action
 *
 * Opens the ItemDialog for creating a new inventory item.
 * The dialog provides a complete form for all item fields with validation.
 */
void MainWindow::onAddItem()
{
    // -------------------------------------------------------------------------
    // Create the ItemDialog for adding a new item
    // -------------------------------------------------------------------------
    // Passing nullptr as the second parameter indicates this is a new item
    // (not editing an existing one)

    ItemDialog dialog(this, nullptr);

    // -------------------------------------------------------------------------
    // Set up category auto-complete suggestions
    // -------------------------------------------------------------------------
    // Get existing categories from the database to help users maintain
    // consistent categorization across items

    QStringList categories = m_database->getCategories();
    dialog.setCategories(categories);

    // -------------------------------------------------------------------------
    // Show the dialog and wait for user response
    // -------------------------------------------------------------------------
    // exec() shows the dialog modally (blocks until dialog closes)
    // Returns QDialog::Accepted if user clicked OK, QDialog::Rejected if cancelled

    if (dialog.exec() != QDialog::Accepted) {
        return;  // User cancelled - do nothing
    }

    // -------------------------------------------------------------------------
    // Get the item data from the dialog and save to database
    // -------------------------------------------------------------------------
    Item newItem = dialog.getItem();

    int newId = m_database->addItem(newItem);

    if (newId != -1) {
        refreshTable();

        // Optional: Show success message
        // statusBar()->showMessage(tr("Item added successfully"), 3000);
    } else {
        QMessageBox::warning(this, tr("Error"),
            tr("Failed to add item to database."));
    }
}

/**
 * @brief Handles the "Edit Item" action
 *
 * Opens the ItemDialog pre-populated with the selected item's data.
 * The dialog allows editing all fields and validates input before saving.
 */
void MainWindow::onEditItem()
{
    int id = getSelectedItemId();
    if (id == -1) {
        QMessageBox::information(this, tr("Edit Item"),
            tr("Please select an item to edit."));
        return;
    }

    // -------------------------------------------------------------------------
    // Load the current item from database
    // -------------------------------------------------------------------------
    std::optional<Item> optItem = m_database->getItem(id);
    if (!optItem.has_value()) {
        QMessageBox::warning(this, tr("Error"),
            tr("Could not load item from database."));
        return;
    }

    Item item = optItem.value();

    // -------------------------------------------------------------------------
    // Create the ItemDialog for editing
    // -------------------------------------------------------------------------
    // Passing the existing item to the constructor pre-populates all fields

    ItemDialog dialog(this, &item);

    // -------------------------------------------------------------------------
    // Set up category auto-complete suggestions
    // -------------------------------------------------------------------------
    QStringList categories = m_database->getCategories();
    dialog.setCategories(categories);

    // -------------------------------------------------------------------------
    // Show the dialog and wait for user response
    // -------------------------------------------------------------------------
    if (dialog.exec() != QDialog::Accepted) {
        return;  // User cancelled - do nothing
    }

    // -------------------------------------------------------------------------
    // Get the updated item data and save to database
    // -------------------------------------------------------------------------
    Item updatedItem = dialog.getItem();

    if (m_database->updateItem(updatedItem)) {
        refreshTable();
    } else {
        QMessageBox::warning(this, tr("Error"),
            tr("Failed to update item in database."));
    }
}

/**
 * @brief Handles the "Delete Item" action
 *
 * Shows a confirmation dialog before deleting.
 */
void MainWindow::onDeleteItem()
{
    int id = getSelectedItemId();
    if (id == -1) {
        QMessageBox::information(this, tr("Delete Item"),
            tr("Please select an item to delete."));
        return;
    }

    // -------------------------------------------------------------------------
    // Get item name for confirmation message
    // -------------------------------------------------------------------------
    std::optional<Item> optItem = m_database->getItem(id);
    QString itemName = optItem.has_value() ? optItem.value().getName() : tr("this item");

    // -------------------------------------------------------------------------
    // Show confirmation dialog
    // -------------------------------------------------------------------------
    // QMessageBox::question() shows a Yes/No dialog and returns which button was clicked

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        tr("Confirm Delete"),
        tr("Are you sure you want to delete \"%1\"?\n\nThis action cannot be undone.")
            .arg(itemName),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No  // Default button
    );

    if (reply != QMessageBox::Yes) {
        return;  // User cancelled
    }

    // -------------------------------------------------------------------------
    // Delete the item
    // -------------------------------------------------------------------------
    if (m_database->deleteItem(id)) {
        refreshTable();
    } else {
        QMessageBox::warning(this, tr("Error"),
            tr("Failed to delete item from database."));
    }
}

/**
 * @brief Handles search text changes
 *
 * This slot is called every time the user types in the search field.
 * It filters the displayed items to match the search query.
 *
 * @param text The current search query (may be empty)
 */
void MainWindow::onSearchChanged(const QString& text)
{
    // Simply refresh the table - refreshTable() handles the search logic
    Q_UNUSED(text);  // We use m_searchEdit->text() in refreshTable()
    refreshTable();
}

/**
 * @brief Updates UI state based on table selection
 *
 * Enables or disables the Edit and Delete actions depending on
 * whether an item is selected.
 */
void MainWindow::onTableSelectionChanged()
{
    bool hasSelection = getSelectedItemId() != -1;

    m_editAction->setEnabled(hasSelection);
    m_deleteAction->setEnabled(hasSelection);
}
