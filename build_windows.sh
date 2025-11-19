#!/bin/bash

# Build script for creating Windows executable
# This script cross-compiles the 'e' blockchain client for Windows

set -e

echo "================================"
echo "e Blockchain - Windows Build"
echo "================================"
echo ""

# Check if MinGW is installed
if ! command -v x86_64-w64-mingw32-gcc &> /dev/null; then
    echo "Error: MinGW cross-compiler not found!"
    echo "Install it with: sudo apt-get install mingw-w64"
    exit 1
fi

echo "MinGW cross-compiler found."

# For simplicity, we'll compile with statically linked OpenSSL
# User needs to have mingw OpenSSL libraries or we use a bundled approach

echo ""
echo "Note: This build requires OpenSSL libraries for Windows."
echo "If you don't have them, you can:"
echo "1. Download from: https://slproweb.com/products/Win32OpenSSL.html"
echo "2. Or build OpenSSL from source for MinGW"
echo ""

# Simple cross-compile approach - compile all C files directly
echo "Compiling for Windows (64-bit)..."

x86_64-w64-mingw32-gcc \
    -Wall -Wextra -O2 \
    -Isrc \
    -DWIN32 \
    src/main.c \
    src/block.c \
    src/transaction.c \
    src/pow.c \
    src/utils.c \
    -o e_blockchain.exe \
    -lssl -lcrypto -lws2_32 -lgdi32 -static-libgcc \
    2>&1

if [ $? -eq 0 ]; then
    echo ""
    echo "================================"
    echo "Build successful!"
    echo "Windows executable: e_blockchain.exe"
    echo "Size: $(ls -lh e_blockchain.exe | awk '{print $5}')"
    echo "================================"
else
    echo ""
    echo "Build failed. See errors above."
    exit 1
fi
