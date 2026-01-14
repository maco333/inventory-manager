/**
 * @file itemdialog.cpp
 * @brief Implementation of the ItemDialog class
 *
 * This file contains all the implementation details for the item dialog,
 * including UI setup, validation, and data retrieval.
 */

#include "itemdialog.h"
#include "item.h"

#include <QLineEdit>
#include <QSpinBox>
#include <QTextEdit>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QCompleter>
#include <QMessageBox>
#include <QPushButton>
#include <QStringListModel>

// =============================================================================
// CONSTRUCTOR
// =============================================================================

/**
 * @brief Constructs the ItemDialog
 *
 * The constructor follows this pattern:
 * 1. Initialize member variables
 * 2. Set up the UI
 * 3. Populate fields with existing data (if editing)
 *
 * @param parent The parent widget (typically MainWindow)
 * @param item   The item to edit, or nullptr for a new item
 */
ItemDialog::ItemDialog(QWidget* parent, const Item* item)
    : QDialog(parent)
    , m_nameEdit(nullptr)
    , m_categoryEdit(nullptr)
    , m_categoryCompleter(nullptr)
    , m_quantitySpinBox(nullptr)
    , m_descriptionEdit(nullptr)
    , m_locationEdit(nullptr)
    , m_buttonBox(nullptr)
    , m_itemId(0)  // Default ID for new items
{
    // -------------------------------------------------------------------------
    // Step 1: Set up the dialog's UI
    // -------------------------------------------------------------------------
    setupUi();

    // -------------------------------------------------------------------------
    // Step 2: Configure window properties
    // -------------------------------------------------------------------------
    // Set the dialog title based on whether we're adding or editing
    if (item) {
        setWindowTitle(tr("Edit Item"));
        m_itemId = item->getId();  // Preserve the original ID

        // -------------------------------------------------------------------------
        // Step 3: Populate fields with existing item data
        // -------------------------------------------------------------------------
        m_nameEdit->setText(item->getName());
        m_categoryEdit->setText(item->getCategory());
        m_quantitySpinBox->setValue(item->getQuantity());
        m_descriptionEdit->setPlainText(item->getDescription());
        m_locationEdit->setText(item->getLocation());
    } else {
        setWindowTitle(tr("Add New Item"));
        // Fields start empty for new items (default state)
    }

    // -------------------------------------------------------------------------
    // Step 4: Set dialog size
    // -------------------------------------------------------------------------
    // setMinimumSize ensures the dialog isn't too small to use
    // resize sets the initial size
    setMinimumSize(400, 350);
    resize(450, 400);
}

// =============================================================================
// UI SETUP
// =============================================================================

/**
 * @brief Creates and arranges all UI components
 *
 * This method builds the following UI structure:
 *
 *   Dialog
 *   └── QVBoxLayout (main layout)
 *       ├── QFormLayout (form with labels and fields)
 *       │   ├── "Name:" - QLineEdit
 *       │   ├── "Category:" - QLineEdit (with QCompleter)
 *       │   ├── "Quantity:" - QSpinBox
 *       │   ├── "Location:" - QLineEdit
 *       │   └── "Description:" - QTextEdit
 *       └── QDialogButtonBox (OK/Cancel buttons)
 *
 * =============================================================================
 * EDUCATIONAL NOTES: QFormLayout
 * =============================================================================
 *
 * QFormLayout is specifically designed for input forms. It:
 * - Automatically aligns labels to the right (or platform-appropriate side)
 * - Pairs labels with their input fields
 * - Handles different screen sizes gracefully
 * - Provides consistent spacing
 *
 * Usage:
 *   formLayout->addRow("Label:", widget);  // Adds label-widget pair
 *   formLayout->addRow(widget);            // Adds spanning widget
 *
 * Comparison with other layouts:
 * - QFormLayout: Best for forms (label-field pairs)
 * - QGridLayout: Best for complex grid arrangements
 * - QVBoxLayout: Best for vertical stacking
 * - QHBoxLayout: Best for horizontal arrangement
 *
 * =============================================================================
 */
void ItemDialog::setupUi()
{
    // -------------------------------------------------------------------------
    // Create the main layout
    // -------------------------------------------------------------------------
    // QVBoxLayout arranges widgets vertically. Passing 'this' makes the
    // dialog the layout's parent and automatically sets it as the dialog's layout.

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(15, 15, 15, 15);  // Padding around edges
    mainLayout->setSpacing(10);  // Space between form and buttons

    // -------------------------------------------------------------------------
    // Create the form layout
    // -------------------------------------------------------------------------
    // QFormLayout is ideal for creating input forms with labels

    QFormLayout* formLayout = new QFormLayout();
    formLayout->setSpacing(10);  // Space between rows
    formLayout->setLabelAlignment(Qt::AlignRight);  // Right-align labels

    // -------------------------------------------------------------------------
    // Name field (required)
    // -------------------------------------------------------------------------
    // QLineEdit is a single-line text input widget

    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setPlaceholderText(tr("Enter item name (required)"));
    m_nameEdit->setMaxLength(200);  // Reasonable limit for item names

    // Add a note that this field is required
    QLabel* nameLabel = new QLabel(tr("Name:"));
    nameLabel->setToolTip(tr("Item name is required"));
    formLayout->addRow(nameLabel, m_nameEdit);

    // -------------------------------------------------------------------------
    // Category field (with auto-complete)
    // -------------------------------------------------------------------------
    // The completer will be configured when setCategories() is called

    m_categoryEdit = new QLineEdit(this);
    m_categoryEdit->setPlaceholderText(tr("Enter category"));
    m_categoryEdit->setMaxLength(100);

    // Create the completer (will be populated later)
    // QCompleter provides auto-completion as the user types
    m_categoryCompleter = new QCompleter(this);
    m_categoryCompleter->setCaseSensitivity(Qt::CaseInsensitive);  // Match regardless of case
    m_categoryCompleter->setFilterMode(Qt::MatchContains);  // Match anywhere in string
    m_categoryEdit->setCompleter(m_categoryCompleter);

    formLayout->addRow(tr("Category:"), m_categoryEdit);

    // -------------------------------------------------------------------------
    // Quantity field
    // -------------------------------------------------------------------------
    // QSpinBox ensures only valid integers within a range can be entered

    m_quantitySpinBox = new QSpinBox(this);
    m_quantitySpinBox->setMinimum(0);         // No negative quantities
    m_quantitySpinBox->setMaximum(999999);    // Reasonable upper limit
    m_quantitySpinBox->setValue(0);           // Default value
    m_quantitySpinBox->setSpecialValueText(tr("0"));  // Display for minimum

    formLayout->addRow(tr("Quantity:"), m_quantitySpinBox);

    // -------------------------------------------------------------------------
    // Location field
    // -------------------------------------------------------------------------
    m_locationEdit = new QLineEdit(this);
    m_locationEdit->setPlaceholderText(tr("Enter storage location"));
    m_locationEdit->setMaxLength(200);

    formLayout->addRow(tr("Location:"), m_locationEdit);

    // -------------------------------------------------------------------------
    // Description field (multi-line)
    // -------------------------------------------------------------------------
    // QTextEdit allows multiple lines of text, unlike QLineEdit

    m_descriptionEdit = new QTextEdit(this);
    m_descriptionEdit->setPlaceholderText(tr("Enter item description (optional)"));
    m_descriptionEdit->setMaximumHeight(100);  // Limit height to prevent dialog becoming huge
    m_descriptionEdit->setTabChangesFocus(true);  // Tab moves to next field instead of inserting tab

    formLayout->addRow(tr("Description:"), m_descriptionEdit);

    // Add the form layout to the main layout
    mainLayout->addLayout(formLayout);

    // Add stretch to push buttons to the bottom
    mainLayout->addStretch();

    // -------------------------------------------------------------------------
    // Create the button box
    // -------------------------------------------------------------------------
    // QDialogButtonBox provides standard dialog buttons with platform-native
    // appearance and button ordering.
    //
    // On Windows: OK is on the left, Cancel on the right
    // On macOS: Cancel is on the left, OK on the right
    // Using QDialogButtonBox ensures correct ordering automatically!

    m_buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel,
        Qt::Horizontal,
        this
    );

    // Set button text for clarity
    m_buttonBox->button(QDialogButtonBox::Ok)->setText(tr("Save"));
    m_buttonBox->button(QDialogButtonBox::Cancel)->setText(tr("Cancel"));

    mainLayout->addWidget(m_buttonBox);

    // -------------------------------------------------------------------------
    // Connect button signals to slots
    // -------------------------------------------------------------------------
    // Instead of connecting OK directly to accept(), we connect to our
    // onAccept() slot first to perform validation.
    //
    // Cancel button connects directly to reject() - no validation needed.

    connect(m_buttonBox, &QDialogButtonBox::accepted,
            this, &ItemDialog::onAccept);
    connect(m_buttonBox, &QDialogButtonBox::rejected,
            this, &QDialog::reject);

    // -------------------------------------------------------------------------
    // Set tab order for keyboard navigation
    // -------------------------------------------------------------------------
    // This ensures users can tab through fields in a logical order

    setTabOrder(m_nameEdit, m_categoryEdit);
    setTabOrder(m_categoryEdit, m_quantitySpinBox);
    setTabOrder(m_quantitySpinBox, m_locationEdit);
    setTabOrder(m_locationEdit, m_descriptionEdit);

    // Set focus to the name field when dialog opens
    m_nameEdit->setFocus();
}

// =============================================================================
// VALIDATION AND ACCEPTANCE
// =============================================================================

/**
 * @brief Validates form input and accepts dialog if valid
 *
 * This slot is called when the user clicks the OK/Save button.
 * It checks that all required fields are filled and valid:
 *
 * 1. Name must not be empty (it's the only required field)
 *
 * If validation fails:
 * - Show an error message explaining the problem
 * - Keep the dialog open so the user can fix the error
 * - Set focus to the problematic field
 *
 * If validation passes:
 * - Call accept() to close the dialog with Accepted result
 *
 * =============================================================================
 * EDUCATIONAL NOTES: Input Validation Best Practices
 * =============================================================================
 *
 * 1. FAIL FAST, FAIL CLEARLY
 *    - Check the most important/common errors first
 *    - Provide clear, specific error messages
 *    - Tell users exactly what they need to fix
 *
 * 2. GUIDE THE USER
 *    - Set focus to the field with the error
 *    - Highlight the problematic field (optional)
 *    - Don't clear other valid fields (frustrating!)
 *
 * 3. VALIDATE ON SUBMIT (not just as they type)
 *    - Typing validation can be annoying for long forms
 *    - Submit validation catches everything at once
 *    - Can be combined with real-time hints for important fields
 *
 * 4. BE FORGIVING
 *    - Trim whitespace from input
 *    - Accept reasonable variations (e.g., different date formats)
 *    - Only reject truly invalid input
 *
 * =============================================================================
 */
void ItemDialog::onAccept()
{
    // -------------------------------------------------------------------------
    // Validation Rule 1: Name is required
    // -------------------------------------------------------------------------
    // trimmed() removes leading/trailing whitespace
    // isEmpty() returns true if the string has zero characters

    QString name = m_nameEdit->text().trimmed();

    if (name.isEmpty()) {
        // Show error message
        QMessageBox::warning(
            this,
            tr("Validation Error"),
            tr("Please enter a name for the item.\n\nThe name field is required.")
        );

        // Set focus to the name field so user can fix it immediately
        m_nameEdit->setFocus();
        m_nameEdit->selectAll();  // Select any existing text for easy replacement

        // Don't accept the dialog - return without calling accept()
        return;
    }

    // -------------------------------------------------------------------------
    // Add more validation rules here as needed
    // -------------------------------------------------------------------------
    // Example: Quantity must be positive for certain categories
    // Example: Location format validation
    // Example: Description length limits

    // -------------------------------------------------------------------------
    // All validation passed - accept the dialog
    // -------------------------------------------------------------------------
    // accept() closes the dialog and exec() returns QDialog::Accepted

    accept();
}

// =============================================================================
// DATA RETRIEVAL
// =============================================================================

/**
 * @brief Creates an Item from the current form values
 *
 * This method collects all the form data and constructs an Item object.
 * It should be called after exec() returns QDialog::Accepted.
 *
 * Note: The returned Item will have:
 * - The original ID if editing (preserved in m_itemId)
 * - ID of 0 if this is a new item (database will assign ID)
 * - All fields populated from form inputs
 * - Timestamps will be handled by the database/Item class
 *
 * @return Item with data from form fields
 */
Item ItemDialog::getItem() const
{
    // Create Item with current form values
    // Note: trimmed() removes leading/trailing whitespace for cleaner data

    return Item(
        m_itemId,                                    // ID (0 for new items, original for edits)
        m_nameEdit->text().trimmed(),                // Name (required)
        m_categoryEdit->text().trimmed(),            // Category
        m_quantitySpinBox->value(),                  // Quantity
        m_descriptionEdit->toPlainText().trimmed(),  // Description
        m_locationEdit->text().trimmed()             // Location
    );
}

// =============================================================================
// CONFIGURATION
// =============================================================================

/**
 * @brief Sets the category auto-complete suggestions
 *
 * The completer will suggest categories as the user types.
 * This helps maintain consistency in category names across items.
 *
 * How QCompleter works:
 * - As user types, completer searches the model for matches
 * - Matching items are shown in a dropdown
 * - User can select a suggestion or continue typing
 * - Our settings: case-insensitive, matches anywhere in string
 *
 * @param categories List of existing category names
 */
void ItemDialog::setCategories(const QStringList& categories)
{
    // Create a new string list model with the categories
    // QStringListModel stores a simple list of strings for the completer
    //
    // Note: We use setModel() which takes ownership of the model,
    // so we don't need to delete it manually.

    QStringListModel* model = new QStringListModel(categories, m_categoryCompleter);
    m_categoryCompleter->setModel(model);
}
