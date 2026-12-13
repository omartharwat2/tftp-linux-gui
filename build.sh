#!/bin/bash

# Configuration
SCRIPT_DIR="$(cd -- "$(dirname -- "$0")" && pwd)"
BUILD_DIR="$SCRIPT_DIR/build"
EXE_NAME="tftp_gui"

echo "--- Building TFTP GUI ---"

# Create build directory if it doesn't exist
cmake -E make_directory "$BUILD_DIR"

# A copied project may contain a CMake cache tied to its previous location.
CACHED_SOURCE="$(sed -n 's/^CMAKE_HOME_DIRECTORY:INTERNAL=//p' "$BUILD_DIR/CMakeCache.txt" 2>/dev/null)"
if [ -n "$CACHED_SOURCE" ] && [ "$CACHED_SOURCE" != "$SCRIPT_DIR" ]; then
    echo "Build cache belongs to another source directory; reconfiguring..."
    cmake -E rm -f "$BUILD_DIR/CMakeCache.txt"
    cmake -E rm -rf "$BUILD_DIR/CMakeFiles"
fi

# Run CMake and Build
cmake -S "$SCRIPT_DIR" -B "$BUILD_DIR" -G Ninja
if [ $? -ne 0 ]; then
    echo "CMake configuration failed!"
    exit 1
fi

cmake --build "$BUILD_DIR"
if [ $? -ne 0 ]; then
    echo "Build failed!"
    exit 1
fi

echo "--- Generating Packages ---"
if ! (cd "$BUILD_DIR" && cpack); then
    echo "Packaging failed!"
    exit 1
fi

echo "--- Build & Packaging Successful ---"
echo "Running the application..."

# Run the application
"$BUILD_DIR/$EXE_NAME"
