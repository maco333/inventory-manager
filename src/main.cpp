/**
 * @file main.cpp
 * @brief Entry point for the InventoryManager application
 *
 * =============================================================================
 * EDUCATIONAL NOTES: Qt Application Architecture
 * =============================================================================
 *
 * Every Qt GUI application follows this basic structure:
 *
 * 1. CREATE QApplication
 *    - Must be created FIRST, before any other Qt objects
 *    - Manages application-wide resources (fonts, clipboard, cursor)
 *    - Handles the event loop (processing mouse clicks, key presses, etc.)
 *    - Only ONE QApplication can exist per process
 *
 * 2. CREATE MAIN WINDOW
 *    - Typically a subclass of QMainWindow
 *    - Contains all your application's UI components
 *    - Can be owned by the stack (created without 'new')
 *
 * 3. SHOW THE WINDOW
 *    - Windows are invisible by default
 *    - Call show() to make them visible
 *
 * 4. RUN THE EVENT LOOP
 *    - app.exec() starts Qt's event loop
 *    - The loop processes user input and system events
 *    - Blocks until the application is closed
 *    - Returns an exit code (0 = success)
 *
 * =============================================================================
 */

#include "mainwindow.h"

#include <QApplication>

/**
 * @brief Application entry point
 *
 * @param argc Argument count from command line
 * @param argv Argument values from command line
 * @return int Exit code (0 for success, non-zero for error)
 */
int main(int argc, char *argv[])
{
    // =========================================================================
    // Step 1: Create the QApplication
    // =========================================================================
    // QApplication manages:
    // - Application-wide settings and resources
    // - The main event loop
    // - Screen/desktop information
    // - Clipboard access
    // - Global styles and themes
    //
    // IMPORTANT: Create this BEFORE any QWidget or other Qt objects!

    QApplication app(argc, argv);

    // =========================================================================
    // Step 2: Set application metadata
    // =========================================================================
    // This metadata is used by:
    // - Qt for storing settings (QSettings default location)
    // - The operating system (task manager, file associations)
    // - About dialogs and crash reports

    QCoreApplication::setApplicationName("InventoryManager");
    QCoreApplication::setApplicationVersion("1.0.0");
    QCoreApplication::setOrganizationName("QtLearning");
    QCoreApplication::setOrganizationDomain("example.com");

    // =========================================================================
    // Step 3: Create and show the main window
    // =========================================================================
    // MainWindow is created on the stack (not with 'new')
    // This means:
    // - It's automatically destroyed when main() returns
    // - No memory leak possible
    // - Simpler code
    //
    // For main windows, stack allocation is preferred because:
    // - The window exists for the entire application lifetime
    // - No parent widget exists to take ownership

    MainWindow mainWindow;
    mainWindow.show();

    // =========================================================================
    // Step 4: Enter the event loop
    // =========================================================================
    // app.exec() starts the Qt event loop. This function:
    // - Processes events (mouse, keyboard, timers, network)
    // - Dispatches signals to connected slots
    // - Redraws widgets when needed
    // - Blocks until QApplication::quit() is called
    //
    // When the user closes the main window:
    // 1. MainWindow receives closeEvent
    // 2. Window is hidden
    // 3. Since it was the last window, app.exec() returns
    // 4. main() returns, MainWindow is destroyed
    // 5. Application exits

    return app.exec();
}
