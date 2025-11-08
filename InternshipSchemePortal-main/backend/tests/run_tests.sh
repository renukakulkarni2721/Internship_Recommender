#!/bin/bash

# Test runner script

set -e

cd "$(dirname "$0")"

echo "Compiling tests..."

g++ -std=c++20 -Wall -Wextra \
    -I../src \
    test_all.cpp \
    ../src/db/Database.cpp \
    -o test_runner \
    -lsqlite3 \
    -lpthread

echo "Running tests..."
./test_runner

echo "Cleaning up..."
rm -f test_runner

echo "Done!"
