# ==============================================================================
# src/CMakeLists.txt - Source Build Configuration
# ==============================================================================
# This file configures how to build the main InventoryManager application.
# It's kept separate from the root CMakeLists.txt for better organization.
# ==============================================================================

# ------------------------------------------------------------------------------
# SECTION 1: Qt Automatic Processing (IMPORTANT for Qt projects!)
# ------------------------------------------------------------------------------
# Qt uses special preprocessing tools that CMake can run automatically.
# These settings MUST be enabled for Qt to work properly.
#
# CMAKE_AUTOMOC (Meta-Object Compiler):
#   - Automatically runs Qt's moc tool on headers with Q_OBJECT macro
#   - moc generates code for signals/slots, properties, and reflection
#   - Without this, you'd get linker errors about missing vtables
#
# CMAKE_AUTORCC (Resource Compiler):
#   - Automatically compiles .qrc resource files (images, icons, etc.)
#   - Resources get embedded into the executable
#   - Example: icons.qrc -> qrc_icons.cpp
#
# CMAKE_AUTOUIC (User Interface Compiler):
#   - Automatically compiles .ui files created with Qt Designer
#   - Converts XML UI definitions to C++ header files
#   - Example: mainwindow.ui -> ui_mainwindow.h
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# ------------------------------------------------------------------------------
# SECTION 2: Define Source Files
# ------------------------------------------------------------------------------
# It's good practice to list source files in a variable for clarity.
# As your project grows, you can organize these into groups.
#
# For now, we just have main.cpp as a placeholder.
# You'll add more files here as you develop:
#   - mainwindow.cpp, mainwindow.h (your main window class)
#   - database.cpp, database.h (database operations)
#   - inventory.cpp, inventory.h (inventory data models)
#   - etc.
set(PROJECT_SOURCES
    main.cpp
    item.h
    item.cpp
    database.h
    database.cpp
    mainwindow.h
    mainwindow.cpp
    itemdialog.h
    itemdialog.cpp
    # Add more source files here as you create them:
)

# ------------------------------------------------------------------------------
# SECTION 3: Create the Executable Target
# ------------------------------------------------------------------------------
# add_executable() creates a build target that produces an executable.
#
# Parameters:
#   - InventoryManager: The name of the executable (becomes InventoryManager.exe on Windows)
#   - ${PROJECT_SOURCES}: The list of source files defined above
#
# The ${} syntax expands the variable to its contents.
# CMake will compile all these files and link them into one executable.
add_executable(InventoryManager
    ${PROJECT_SOURCES}
)

# ------------------------------------------------------------------------------
# SECTION 4: Link Qt Libraries
# ------------------------------------------------------------------------------
# target_link_libraries() specifies which libraries our executable needs.
#
# Parameters:
#   - InventoryManager: The target we're configuring (from add_executable above)
#   - PRIVATE: These dependencies are internal to our target
#       - PRIVATE: Only this target uses these libraries
#       - PUBLIC: Both this target AND targets that link to us need them
#       - INTERFACE: Only targets that link to us need them
#
# Qt6::Widgets: The Qt Widgets module for GUI components
#   - Provides: QApplication, QMainWindow, QPushButton, QLabel, etc.
#
# Qt6::Sql: The Qt SQL module for database operations
#   - Provides: QSqlDatabase, QSqlQuery, QSqlTableModel, etc.
#   - Supports SQLite (built-in), MySQL, PostgreSQL, ODBC, etc.
#
# Using the Qt6:: namespace is the "modern CMake" way and is preferred.
target_link_libraries(InventoryManager
    PRIVATE
        Qt6::Widgets
        Qt6::Sql
)

# ------------------------------------------------------------------------------
# SECTION 5: Include Directories (Optional, for custom headers)
# ------------------------------------------------------------------------------
# target_include_directories() adds folders where the compiler looks for headers.
#
# CMAKE_CURRENT_SOURCE_DIR: The directory containing this CMakeLists.txt (src/)
#
# This allows you to use #include "myheader.h" instead of #include "../src/myheader.h"
# PRIVATE means only this target (InventoryManager) gets these include paths.
target_include_directories(InventoryManager
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# ------------------------------------------------------------------------------
# SECTION 6: Compiler Warnings (Good Practice for Code Quality)
# ------------------------------------------------------------------------------
# target_compile_options() adds compiler flags to a specific target.
#
# We use generator expressions $<...> to set different flags for different compilers:
#   - $<CXX_COMPILER_ID:MSVC>: True if using Microsoft Visual C++
#   - $<NOT:...>: Negates the condition (true for GCC, Clang, etc.)
#
# MSVC warnings:
#   - /W4: Warning level 4 (high, catches most issues)
#   - /WX commented out: Would treat warnings as errors (enable when ready)
#
# GCC/Clang warnings:
#   - -Wall: Enable "all" common warnings
#   - -Wextra: Enable extra warnings beyond -Wall
#   - -Wpedantic: Warn about non-standard C++ code
#   - -Werror commented out: Would treat warnings as errors
target_compile_options(InventoryManager
    PRIVATE
        # MSVC (Microsoft Visual C++) compiler options
        $<$<CXX_COMPILER_ID:MSVC>:
            /W4         # High warning level
            # /WX       # Uncomment to treat warnings as errors
        >
        # GCC and Clang compiler options
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:
            -Wall       # Enable common warnings
            -Wextra     # Enable extra warnings
            -Wpedantic  # Strict ISO C++ compliance warnings
            # -Werror   # Uncomment to treat warnings as errors
        >
)

# ------------------------------------------------------------------------------
# SECTION 7: Windows-Specific Settings
# ------------------------------------------------------------------------------
# On Windows, we might want to suppress the console window for GUI apps.
# WIN32_EXECUTABLE property makes it a Windows GUI application.
# Uncomment if you don't want a console window appearing with your app.
#
# set_target_properties(InventoryManager PROPERTIES
#     WIN32_EXECUTABLE TRUE
# )

# ------------------------------------------------------------------------------
# Build Information Message
# ------------------------------------------------------------------------------
message(STATUS "Configured InventoryManager executable")
message(STATUS "  Source directory: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "  Auto MOC: ${CMAKE_AUTOMOC}")
message(STATUS "  Auto RCC: ${CMAKE_AUTORCC}")
message(STATUS "  Auto UIC: ${CMAKE_AUTOUIC}")
