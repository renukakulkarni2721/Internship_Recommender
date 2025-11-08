#!/bin/bash

# Run script for Internship Recommender Backend

cd "$(dirname "$0")"

# Check if binary exists
if [ ! -f "build/internship_server" ]; then
    echo "Binary not found. Building..."
    ./build.sh
fi

# Run the server
cd build
./internship_server "$@"
