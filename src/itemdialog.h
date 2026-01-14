/**
 * @file itemdialog.h
 * @brief Dialog for adding and editing inventory items
 *
 * =============================================================================
 * EDUCATIONAL NOTES: QDialog and Modal Dialogs
 * =============================================================================
 *
 * A DIALOG is a secondary window that appears on top of the main window to:
 * - Get input from the user (like this ItemDialog)
 * - Display information (like a message box)
 * - Ask for confirmation (like a "Save changes?" dialog)
 *
 * MODAL vs NON-MODAL DIALOGS:
 *
 * 1. MODAL DIALOGS (what we use here)
 *    - Block interaction with the parent window until closed
 *    - User MUST respond before continuing with the main application
 *    - Displayed using exec() which blocks until dialog closes
 *    - Examples: Save dialog, login form, item editor
 *
 * 2. NON-MODAL DIALOGS
 *    - Allow interaction with both the dialog and parent window
 *    - User can switch between windows freely
 *    - Displayed using show() which returns immediately
 *    - Examples: Find/Replace dialog, toolbox windows
 *
 * DIALOG RESULT CODES:
 *
 * When a modal dialog closes, it returns a result code:
 * - QDialog::Accepted (1): User confirmed/saved (clicked OK)
 * - QDialog::Rejected (0): User cancelled (clicked Cancel or closed window)
 *
 * These codes come from calling accept() or reject() slots:
 *   - OK button -> calls accept() -> dialog closes with Accepted result
 *   - Cancel button -> calls reject() -> dialog closes with Rejected result
 *   - Close (X) button -> calls reject() by default
 *
 * Usage pattern:
 * @code
 *   ItemDialog dialog(parentWidget, &existingItem);
 *   if (dialog.exec() == QDialog::Accepted) {
 *       // User clicked OK, get the data
 *       Item item = dialog.getItem();
 *       // Save item...
 *   }
 *   // If Rejected, user cancelled - do nothing
 * @endcode
 *
 * =============================================================================
 * EDUCATIONAL NOTES: Form Validation Patterns
 * =============================================================================
 *
 * Form validation ensures user input meets required criteria before accepting.
 * Common validation patterns in Qt:
 *
 * 1. ON-SUBMIT VALIDATION (what we use here)
 *    - Validate when user clicks OK
 *    - Show error message if invalid
 *    - Keep dialog open so user can fix errors
 *    - Good for: complex forms, multiple dependent fields
 *
 * 2. REAL-TIME VALIDATION
 *    - Validate as user types (using textChanged signals)
 *    - Disable OK button until valid
 *    - Show inline error indicators
 *    - Good for: simple forms, immediate feedback
 *
 * 3. INPUT MASKS / VALIDATORS
 *    - Qt provides QValidator classes (QIntValidator, QRegularExpressionValidator)
 *    - Restrict what can be typed in a field
 *    - Good for: formatted input (phone numbers, dates, etc.)
 *
 * =============================================================================
 */

#ifndef ITEMDIALOG_H
#define ITEMDIALOG_H

#include <QDialog>

// Forward declarations - reduces compile-time dependencies
class QLineEdit;
class QSpinBox;
class QTextEdit;
class QDialogButtonBox;
class QCompleter;
class Item;

/**
 * @class ItemDialog
 * @brief A dialog for creating new inventory items or editing existing ones
 *
 * This dialog provides a form with fields for all Item properties:
 * - Name (required)
 * - Category (with auto-complete suggestions)
 * - Quantity (spinner for numeric input)
 * - Description (multi-line text)
 * - Location
 *
 * Usage for adding a new item:
 * @code
 *   ItemDialog dialog(this);  // nullptr means new item
 *   dialog.setCategories(existingCategories);
 *   if (dialog.exec() == QDialog::Accepted) {
 *       Item newItem = dialog.getItem();
 *       database->addItem(newItem);
 *   }
 * @endcode
 *
 * Usage for editing an existing item:
 * @code
 *   ItemDialog dialog(this, &existingItem);
 *   dialog.setCategories(existingCategories);
 *   if (dialog.exec() == QDialog::Accepted) {
 *       Item updatedItem = dialog.getItem();
 *       database->updateItem(updatedItem);
 *   }
 * @endcode
 */
class ItemDialog : public QDialog
{
    // Q_OBJECT macro is REQUIRED for any class using signals/slots
    // It enables:
    // - Signal/slot connections
    // - Dynamic property system
    // - Meta-object features (qobject_cast, etc.)
    Q_OBJECT

public:
    /**
     * @brief Constructs the item dialog
     *
     * @param parent The parent widget (typically the main window)
     * @param item   Pointer to an existing Item for editing, or nullptr for new item
     *
     * If item is nullptr, the dialog starts with empty fields (add mode).
     * If item is provided, fields are pre-filled with its values (edit mode).
     */
    explicit ItemDialog(QWidget* parent = nullptr, const Item* item = nullptr);

    /**
     * @brief Destructor
     *
     * Default destructor is sufficient because all child widgets are
     * owned by the dialog through Qt's parent-child system.
     */
    ~ItemDialog() override = default;

    /**
     * @brief Creates an Item from the current form values
     *
     * Call this after exec() returns Accepted to get the user's input.
     * The returned Item will have:
     * - The same ID as the original item (if editing), or 0 (if new)
     * - All fields populated from the form inputs
     *
     * @return Item populated with form data
     */
    Item getItem() const;

    /**
     * @brief Sets the category auto-complete suggestions
     *
     * The category field will offer these suggestions as the user types.
     * Typically, pass a list of existing categories from the database
     * to help users maintain consistent categorization.
     *
     * @param categories List of category names for auto-complete
     */
    void setCategories(const QStringList& categories);

private slots:
    /**
     * @brief Validates form input and accepts the dialog if valid
     *
     * Connected to the OK button. Performs validation:
     * - Name must not be empty
     * - (Add more validation rules as needed)
     *
     * If validation passes, calls accept() to close the dialog.
     * If validation fails, shows an error message and keeps dialog open.
     */
    void onAccept();

private:
    /**
     * @brief Sets up all UI components
     *
     * Creates the form layout with:
     * - Labels and input fields for each Item property
     * - OK and Cancel buttons
     * - Connects signals to slots
     */
    void setupUi();

    // =========================================================================
    // PRIVATE MEMBER VARIABLES
    // =========================================================================
    // These are pointers to the UI elements. Qt's parent-child ownership
    // system manages their lifetime - they are deleted when the dialog is.
    //
    // The m_ prefix indicates member variables (a common naming convention).
    // =========================================================================

    /**
     * @brief Input field for item name (required field)
     */
    QLineEdit* m_nameEdit;

    /**
     * @brief Input field for category with auto-complete
     *
     * A QCompleter will be attached to this field to provide
     * suggestions from existing categories.
     */
    QLineEdit* m_categoryEdit;

    /**
     * @brief Completer for category auto-complete suggestions
     */
    QCompleter* m_categoryCompleter;

    /**
     * @brief Spin box for quantity input
     *
     * QSpinBox ensures the user can only enter valid integers
     * within a defined range (0 to max).
     */
    QSpinBox* m_quantitySpinBox;

    /**
     * @brief Multi-line text editor for item description
     *
     * QTextEdit allows multiple lines of text, unlike QLineEdit.
     */
    QTextEdit* m_descriptionEdit;

    /**
     * @brief Input field for storage location
     */
    QLineEdit* m_locationEdit;

    /**
     * @brief Standard button box with OK and Cancel buttons
     *
     * QDialogButtonBox provides platform-native button ordering
     * (e.g., OK/Cancel on Windows vs Cancel/OK on macOS).
     */
    QDialogButtonBox* m_buttonBox;

    /**
     * @brief The ID of the item being edited (0 for new items)
     *
     * We store this to preserve the ID when returning the item.
     * New items have ID 0, which tells the database to generate an ID.
     */
    int m_itemId;
};

#endif // ITEMDIALOG_H
