#!/bin/bash

# DNA/RNA Sequence Analyzer Build Script
# Automaton-Based Pattern Matching System

echo "╔═══════════════════════════════════════════════════════════╗"
echo "║     DNA/RNA SEQUENCE ANALYZER - BUILD SYSTEM             ║"
echo "║     Automaton-Based Pattern Matching v1.0                ║"
echo "╚═══════════════════════════════════════════════════════════╝"
echo ""

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

# Check if cmake is installed
if ! command -v cmake &> /dev/null; then
    echo -e "${RED}Error: CMake is not installed. Please install CMake first.${NC}"
    exit 1
fi

# Check if g++ is installed
if ! command -v g++ &> /dev/null; then
    echo -e "${RED}Error: g++ is not installed. Please install g++ first.${NC}"
    exit 1
fi

echo -e "${CYAN}[1/4] Creating build directory...${NC}"
# Portable create build directory (works in bash and MSYS/PowerShell contexts)
mkdir -p build 2>/dev/null || mkdir build 2>/dev/null || true
cd build

echo -e "${CYAN}[2/4] Running CMake configuration...${NC}"
# Choose appropriate make tool and generator for Windows (MinGW) if available
MAKE_CMD="make"
if ! command -v ${MAKE_CMD} &> /dev/null; then
    if command -v mingw32-make &> /dev/null; then
        MAKE_CMD="mingw32-make"
    fi
fi

# If using MinGW make, request MinGW Makefiles generator
CMAKE_GEN=""
if [ "${MAKE_CMD}" = "mingw32-make" ]; then
    CMAKE_GEN="-G \"MinGW Makefiles\""
fi

# Run CMake with chosen generator and compilers if present
if [ "${MAKE_CMD}" = "mingw32-make" ]; then
    cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER="C:/msys64/mingw64/bin/gcc.exe" -DCMAKE_CXX_COMPILER="C:/msys64/mingw64/bin/g++.exe"
else
    cmake .. -DCMAKE_BUILD_TYPE=Release
fi

if [ $? -ne 0 ]; then
    echo -e "${RED}CMake configuration failed!${NC}"
    exit 1
fi

echo -e "${CYAN}[3/4] Compiling source files...${NC}"
# Use detected make command; fall back to single-threaded if nproc not available
if command -v nproc &> /dev/null; then
    ${MAKE_CMD} -j$(nproc)
elif [ "${MAKE_CMD}" = "mingw32-make" ]; then
    ${MAKE_CMD} -j 4
else
    ${MAKE_CMD}
fi

if [ $? -ne 0 ]; then
    echo -e "${RED}Compilation failed!${NC}"
    exit 1
fi

echo -e "${CYAN}[4/4] Build completed successfully!${NC}"
echo ""
echo -e "${GREEN}✓ Executable created: build/dna_analyzer${NC}"
echo ""
echo -e "${YELLOW}Usage:${NC}"
echo "  Interactive mode:  ./build/dna_analyzer"
echo "  File mode:         ./build/dna_analyzer <sequence_file.txt>"
echo ""
echo -e "${CYAN}Example:${NC}"
echo "  ./build/dna_analyzer samples/example_dna.txt"
echo ""