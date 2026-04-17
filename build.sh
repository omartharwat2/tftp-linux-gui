#!/bin/bash

# Configuration
BUILD_DIR="build"
EXE_NAME="tftp_gui"

echo "--- Building TFTP GUI ---"

# Create build directory if it doesn't exist
mkdir -p "$BUILD_DIR"

# Run CMake and Build
cmake -B "$BUILD_DIR" -G Ninja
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
cd "$BUILD_DIR" && cpack && cd ..

echo "--- Build & Packaging Successful ---"
echo "Running the application..."

# Run the application
./"$BUILD_DIR"/"$EXE_NAME"
