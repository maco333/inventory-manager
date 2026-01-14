# ==============================================================================
# CMakeLists.txt - Root CMake Configuration for InventoryManager
# ==============================================================================
# This is the main CMake configuration file for the project. CMake reads this
# file to understand how to build your project across different platforms.
# ==============================================================================

# ------------------------------------------------------------------------------
# SECTION 1: Minimum CMake Version
# ------------------------------------------------------------------------------
# cmake_minimum_required() specifies the minimum version of CMake required.
# Version 3.16 is chosen because:
#   - It has good support for Qt6
#   - It includes modern CMake features like FetchContent improvements
#   - It's widely available on most systems
# If someone tries to build with an older CMake, they'll get a clear error.
cmake_minimum_required(VERSION 3.16)

# ------------------------------------------------------------------------------
# SECTION 2: Project Declaration
# ------------------------------------------------------------------------------
# project() defines the project name and metadata.
# Parameters:
#   - InventoryManager: The project name (used in IDE titles, package names)
#   - VERSION 1.0.0: Semantic versioning (major.minor.patch)
#   - DESCRIPTION: Human-readable description of what this project does
#   - LANGUAGES CXX: We're using C++ (CXX is CMake's name for C++)
project(InventoryManager
    VERSION 1.0.0
    DESCRIPTION "A Qt6-based inventory management application"
    LANGUAGES CXX
)

# ------------------------------------------------------------------------------
# SECTION 3: C++ Standard Configuration
# ------------------------------------------------------------------------------
# These settings configure the C++ standard for the entire project.
#
# CMAKE_CXX_STANDARD: Sets C++17 as our language standard
#   - C++17 gives us features like std::optional, std::filesystem, if-init, etc.
#
# CMAKE_CXX_STANDARD_REQUIRED: When ON, CMake will error if C++17 isn't available
#   - Without this, CMake might silently fall back to an older standard
#
# CMAKE_CXX_EXTENSIONS: When OFF, we use standard C++ without compiler extensions
#   - This improves portability across different compilers (GCC, Clang, MSVC)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ------------------------------------------------------------------------------
# SECTION 4: Qt6 Configuration
# ------------------------------------------------------------------------------
# find_package() locates external libraries installed on your system.
#
# Qt6: The Qt framework version 6
# REQUIRED: Build will fail if Qt6 isn't found (not optional)
# COMPONENTS: Specific Qt modules we need:
#   - Widgets: GUI components (buttons, windows, dialogs, etc.)
#   - Sql: Database connectivity (SQLite, MySQL, PostgreSQL, etc.)
#
# After this call, we can use Qt6::Widgets and Qt6::Sql as link targets.
# Make sure Qt6 is installed and CMAKE_PREFIX_PATH points to it if needed.
find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

# ------------------------------------------------------------------------------
# SECTION 5: Google Test Setup via FetchContent
# ------------------------------------------------------------------------------
# FetchContent is a CMake module that downloads dependencies at configure time.
# This is preferred over git submodules because:
#   - No manual submodule initialization required
#   - Version is locked in CMakeLists.txt (reproducible builds)
#   - Works seamlessly with CI/CD systems

# Include the FetchContent module to make its functions available
include(FetchContent)

# FetchContent_Declare() tells CMake WHERE to get GoogleTest
# Parameters:
#   - googletest: A name we choose to identify this dependency
#   - GIT_REPOSITORY: The GitHub URL to clone from
#   - GIT_TAG: The specific version/tag to use (v1.14.0 is stable)
#
# Using a specific tag (not 'main') ensures reproducible builds.
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)

# On Windows, prevent GoogleTest from overriding our compiler/linker settings
# This avoids conflicts with the runtime library (static vs dynamic linking)
# Without this, you might get linker errors on Windows with MSVC
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

# FetchContent_MakeAvailable() does the actual download and makes targets available
# After this call, we can use GTest::gtest, GTest::gtest_main, etc.
FetchContent_MakeAvailable(googletest)

# ------------------------------------------------------------------------------
# SECTION 6: Enable Testing with CTest
# ------------------------------------------------------------------------------
# enable_testing() activates CMake's built-in testing framework (CTest).
# This allows you to:
#   - Run all tests with: cmake --build . --target test
#   - Or simply: ctest (from the build directory)
#   - Integrate with CI/CD systems that understand CTest
#
# This must be called in the root CMakeLists.txt, not in subdirectories.
enable_testing()

# ------------------------------------------------------------------------------
# SECTION 7: Add Subdirectories
# ------------------------------------------------------------------------------
# add_subdirectory() tells CMake to process CMakeLists.txt in other folders.
# This is how we organize a multi-folder project:
#   - src/: Contains the main application source code
#   - tests/: Contains unit tests
#
# CMake will process these in order, so if tests depend on src, src comes first.
# Each subdirectory has its own CMakeLists.txt with specific build instructions.
add_subdirectory(src)
add_subdirectory(tests)

# ------------------------------------------------------------------------------
# SECTION 8: Print Configuration Summary (Optional but Educational)
# ------------------------------------------------------------------------------
# message() prints information during CMake configuration.
# STATUS messages appear with "--" prefix and are good for debugging.
# This helps users verify their configuration is correct.
message(STATUS "")
message(STATUS "=== InventoryManager Configuration Summary ===")
message(STATUS "CMake version: ${CMAKE_VERSION}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Qt6 version: ${Qt6_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Install prefix: ${CMAKE_INSTALL_PREFIX}")
message(STATUS "==============================================")
message(STATUS "")
