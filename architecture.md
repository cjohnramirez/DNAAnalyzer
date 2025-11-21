# Complete Project Directory Structure

## Full Directory Layout

```
DNAAnalyzer/
│
├── src/
│   ├── main.cpp
│   ├── cli/
│   │   └── CLI.cpp
│   ├── core/
│   │   └── SequenceAnalyzer.cpp
│   └── automata/
│       ├── FiniteAutomaton.cpp
│       └── PushdownAutomaton.cpp
│
├── include/
│   ├── cli/
│   │   └── CLI.hpp
│   ├── core/
│   │   └── SequenceAnalyzer.hpp
│   └── automata/
│       ├── FiniteAutomaton.hpp
│       └── PushdownAutomaton.hpp
│
├── samples/
│   ├── example_dna.txt
│   ├── example_rna.txt
│   └── motif_test.txt
│
├── build/                  (created during build)
│   └── dna_analyzer       (executable)
│
├── CMakeLists.txt
├── build.sh
└── README.md
```

## File Placement Guide

### 1. Main Source Files (`src/`)

**src/main.cpp**
- Entry point of the application
- Handles command-line arguments
- Initializes CLI

**src/cli/CLI.cpp**
- Command-line interface implementation
- User interaction logic
- Colored output formatting
- Menu system

**src/core/SequenceAnalyzer.cpp**
- Core analysis engine
- Pattern matching algorithms
- Statistics calculation
- Motif detection

**src/automata/FiniteAutomaton.cpp**
- Finite state machine implementation
- KMP-based pattern matching
- State transitions

**src/automata/PushdownAutomaton.cpp**
- Pushdown automaton with stack
- Palindrome detection
- Context-free pattern matching

### 2. Header Files (`include/`)

**include/cli/CLI.hpp**
- CLI class declaration
- Color enum
- Function prototypes

**include/core/SequenceAnalyzer.hpp**
- SequenceAnalyzer class declaration
- MatchResult and Statistics structs
- Algorithm interfaces

**include/automata/FiniteAutomaton.hpp**
- FiniteAutomaton class declaration
- State structure
- Transition table types

**include/automata/PushdownAutomaton.hpp**
- PushdownAutomaton class declaration
- Stack symbol enum
- PDA state structures

### 3. Sample Data (`samples/`)

**samples/example_dna.txt**
```
ATGCTAGCTAGCTAGCTATAAAAGGCCAATCTGGGCGGAATAAAGCCACCATGG
CGCGCGCGATATATATGCGCGCGC
```

**samples/example_rna.txt**
```
AUGCUAGCUAGCUAGCUAUAAAAGGCCAAUCUGGGCGGAAUAAAGCCACCAUGG
CGCGCGCGAUAUAUAUGCGCGCGC
```

**samples/motif_test.txt**
```
GGGCGGTATAAAGGGCGGGCCAATCTATAAAAGCCACCATGG
```

### 4. Build Configuration

**CMakeLists.txt**
- CMake configuration
- Compiler settings
- Include paths
- Source file definitions

**build.sh**
- Automated build script
- Directory creation
- CMake invocation
- Compilation automation

## Setup Instructions

### Step 1: Create Directory Structure

```bash
mkdir -p DNAAnalyzer/src/{cli,core,automata}
mkdir -p DNAAnalyzer/include/{cli,core,automata}
mkdir -p DNAAnalyzer/samples
cd DNAAnalyzer
```

### Step 2: Create All Files

Place each file in its designated location according to the structure above.

### Step 3: Create Sample Data Files

```bash
echo "ATGCTAGCTAGCTAGCTATAAAAGGCCAATCTGGGCGGAATAAAGCCACCATGG" > samples/example_dna.txt
echo "AUGCUAGCUAGCUAGCUAUAAAAGGCCAAUCUGGGCGGAAUAAAGCCACCAUGG" > samples/example_rna.txt
```

### Step 4: Make Build Script Executable

```bash
chmod +x build.sh
```

### Step 5: Build the Project

```bash
./build.sh
```

### Step 6: Run the Application

```bash
# Interactive mode
./build/dna_analyzer

# File mode
./build/dna_analyzer samples/example_dna.txt
```

## File Dependencies

### Dependency Graph

```
main.cpp
  └── CLI.hpp
      └── SequenceAnalyzer.hpp
          ├── FiniteAutomaton.hpp
          └── PushdownAutomaton.hpp

CLI.cpp
  └── CLI.hpp
  └── SequenceAnalyzer.hpp

SequenceAnalyzer.cpp
  └── SequenceAnalyzer.hpp
  ├── FiniteAutomaton.hpp
  └── PushdownAutomaton.hpp

FiniteAutomaton.cpp
  └── FiniteAutomaton.hpp
  └── SequenceAnalyzer.hpp (for MatchResult)

PushdownAutomaton.cpp
  └── PushdownAutomaton.hpp
  └── SequenceAnalyzer.hpp (for MatchResult)
```

## Build Output

After successful build:

```
build/
├── CMakeCache.txt
├── CMakeFiles/
├── cmake_install.cmake
├── Makefile
└── dna_analyzer (executable)
```

## Troubleshooting

### Issue: Headers not found
**Solution**: Verify include directories in CMakeLists.txt match your structure

### Issue: Linking errors
**Solution**: Ensure all .cpp files are listed in CMakeLists.txt SOURCES

### Issue: Build script permission denied
**Solution**: Run `chmod +x build.sh`

### Issue: CMake version error
**Solution**: Update CMake or change minimum version in CMakeLists.txt

## Clean Build

To start fresh:

```bash
rm -rf build/
./build.sh
```

## Installation

To install system-wide (optional):

```bash
cd build
sudo make install
```

This installs to `/usr/local/bin/dna_analyzer`