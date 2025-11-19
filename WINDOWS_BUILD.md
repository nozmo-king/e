# Building 'e' Blockchain for Windows

This document explains how to build a Windows executable (.exe) for the 'e' blockchain client.

## Method 1: Cross-Compile from Linux (Current Environment)

### Prerequisites

You need OpenSSL libraries compiled for Windows. Here are your options:

#### Option A: Using Pre-built OpenSSL for MinGW

1. **Download pre-built OpenSSL for MinGW:**
   ```bash
   # Create a directory for Windows libraries
   mkdir -p win_libs
   cd win_libs

   # Download OpenSSL binaries for MinGW
   # You can get these from:
   # - https://github.com/openssl/openssl (build from source)
   # - https://packages.msys2.org/package/mingw-w64-x86_64-openssl
   ```

2. **Build with MinGW:**
   ```bash
   x86_64-w64-mingw32-gcc \
       -Wall -Wextra -O2 -Isrc -Iwin_libs/include \
       src/main.c src/block.c src/transaction.c src/pow.c src/utils.c \
       -o e_blockchain.exe \
       -Lwin_libs/lib -lssl -lcrypto -lws2_32 -lgdi32 -lcrypt32
   ```

#### Option B: Using MSYS2 (Recommended for easy setup)

If you have access to a Windows machine with MSYS2:

1. **Install MSYS2** from https://www.msys2.org/

2. **Install build tools and OpenSSL:**
   ```bash
   pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-openssl make
   ```

3. **Build the project:**
   ```bash
   make
   ```

## Method 2: Native Windows Build

### Using Visual Studio

If you prefer using Visual Studio on Windows:

1. **Install Visual Studio** with C++ development tools

2. **Install OpenSSL for Windows:**
   - Download from: https://slproweb.com/products/Win32OpenSSL.html
   - Install the Win64 version (e.g., Win64 OpenSSL v3.x.x)

3. **Create a Visual Studio project:**
   - Add all .c files from src/ directory
   - Add all .h files from src/ directory
   - Configure include directories to point to OpenSSL include folder
   - Configure library directories to point to OpenSSL lib folder
   - Link against: libssl.lib, libcrypto.lib

4. **Build the project**

### Using MinGW on Windows

1. **Install MinGW-w64** from https://www.mingw-w64.org/

2. **Install OpenSSL:**
   - Download from https://slproweb.com/products/Win32OpenSSL.html
   - Or use MSYS2 package manager

3. **Build:**
   ```bash
   gcc -Wall -Wextra -O2 -Isrc -I/path/to/openssl/include \
       src/main.c src/block.c src/transaction.c src/pow.c src/utils.c \
       -o e_blockchain.exe \
       -L/path/to/openssl/lib -lssl -lcrypto -lws2_32
   ```

## Method 3: Docker Build (Cross-Platform)

Create a Docker container with all dependencies:

```dockerfile
FROM ubuntu:latest

RUN apt-get update && apt-get install -y \
    mingw-w64 \
    gcc \
    make \
    wget \
    unzip

# Install OpenSSL for MinGW (you'll need to add appropriate source)
# ... OpenSSL setup ...

WORKDIR /build
COPY . .

RUN make -f Makefile.win
```

## Quick Start (If you have OpenSSL for MinGW)

If you already have OpenSSL libraries for MinGW installed:

```bash
./build_windows.sh
```

## Distributing the Windows Executable

When distributing e_blockchain.exe, you may need to include:
- libssl DLL files
- libcrypto DLL files
- Other MinGW runtime DLLs (if not statically linked)

Or build with static linking:
```bash
-static-libgcc -static-libstdc++
```

## Testing the Windows Executable

On Windows:
```cmd
e_blockchain.exe
```

On Linux with Wine:
```bash
wine e_blockchain.exe
```

## Troubleshooting

**Error: "openssl/sha.h: No such file or directory"**
- Install OpenSSL development libraries for MinGW
- Add -I flag pointing to OpenSSL include directory

**Error: "undefined reference to SHA512_Init"**
- Link against OpenSSL libraries with -lssl -lcrypto
- Add -L flag pointing to OpenSSL lib directory

**Missing DLL errors on Windows:**
- Include OpenSSL DLL files with your executable
- Or build with -static flag for static linking

## Alternative: Portable Build Script

See `build_windows.sh` for an automated build script that handles the compilation process.
