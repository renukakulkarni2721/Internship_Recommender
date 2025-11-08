#!/bin/bash

# Build script for Internship Recommender Backend
# Requires: g++ with C++20 support, SQLite3 development libraries

set -e

echo "Building Internship Recommender Backend..."

# Check for required tools
if ! command -v g++ &> /dev/null; then
    echo "Error: g++ not found. Please install g++."
    exit 1
fi

# Create build directory
mkdir -p build
cd build

# Compile all source files
echo "Compiling source files..."

g++ -std=c++20 -O2 -Wall -Wextra \
    -I../src \
    ../src/main.cpp \
    ../src/app/AppServer.cpp \
    ../src/db/Database.cpp \
    -o internship_server \
    -lsqlite3 \
    -lpthread

echo "Build successful! Binary: build/internship_server"
echo ""
echo "To run the server:"
echo "  cd build && ./internship_server"
echo ""
