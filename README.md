# DNA/RNA Sequence Analyzer
## Automaton-Based Pattern Matching System v1.0

A sophisticated C++ implementation using finite and pushdown automata for DNA/RNA sequence analysis, motif detection, and pattern matching.

---

## 🧬 Features

### Core Capabilities
- **Exact Pattern Matching**: KMP-based finite automaton for efficient exact string matching
- **Approximate Matching**: Fuzzy search with configurable edit distance
- **Known Motif Detection**: Search for biological motifs (TATA box, CAAT box, GC box, Kozak sequence, Poly-A signal)
- **Pushdown Automaton Search**: Stack-based pattern recognition for palindromic sequences and nested structures
- **GC Content Analysis**: Calculate and visualize GC content with interpretation
- **Sequence Statistics**: Comprehensive nucleotide composition analysis

### Technical Features
- Finite State Automaton (FSA) for exact pattern matching
- Pushdown Automaton (PDA) for context-free pattern recognition
- KMP algorithm for linear-time string matching
- Levenshtein distance for approximate matching
- Stack-based palindrome detection (RNA hairpin loops)
- Watson-Crick base pair validation

---

## 📁 Project Structure

```
DNAAnalyzer/
├── src/
│   ├── main.cpp                    # Entry point
│   ├── cli/
│   │   └── CLI.cpp                 # Command-line interface implementation
│   ├── core/
│   │   └── SequenceAnalyzer.cpp   # Core analysis logic
│   └── automata/
│       ├── FiniteAutomaton.cpp    # Finite state automaton
│       └── PushdownAutomaton.cpp  # Pushdown automaton with stack
├── include/
│   ├── cli/
│   │   └── CLI.hpp
│   ├── core/
│   │   └── SequenceAnalyzer.hpp
│   └── automata/
│       ├── FiniteAutomaton.hpp
│       └── PushdownAutomaton.hpp
├── samples/
│   └── example_dna.txt            # Sample DNA sequences
├── CMakeLists.txt                 # CMake build configuration
├── build.sh                       # Build automation script
└── README.md                      # This file
```

---

## 🔧 Requirements

- **C++ Compiler**: g++ or clang++ with C++17 support
- **CMake**: Version 3.10 or higher
- **Operating System**: Linux, macOS, or Windows (with MinGW/WSL)

---

## 🚀 Building the Project

### Method 1: Using build.sh (Recommended)

```bash
chmod +x build.sh
./build.sh
```

### Method 2: Manual CMake Build

```bash
mkdir build
cd build
cmake ..
make -j$(nproc)
```

---

## 💻 Usage

### Interactive Mode

```bash
./build/dna_analyzer
```

You'll be prompted to enter a DNA/RNA sequence or load from a file.

### File Mode

```bash
./build/dna_analyzer sequence.txt
```

### Example Session

```
Enter DNA/RNA sequence: ATGCATGCTAGCTAGCTAGC

✓ Sequence loaded successfully!
  Length: 20 nucleotides
  Preview: ATGCATGCTAGCTAGCTAGC

┌─────────────────────────────────────┐
│         ANALYSIS OPTIONS            │
├─────────────────────────────────────┤
│ 1. Exact Pattern Matching           │
│ 2. Approximate Matching             │
│ 3. Known Motif Search               │
│ 4. GC Content Analysis              │
│ 5. Sequence Statistics              │
│ 6. Pushdown Automaton Search        │
│ 7. Load New Sequence                │
│ 0. Exit                             │
└─────────────────────────────────────┘

Select option: 1
Enter pattern to search: TAGC

⚙ Running automaton-based exact matcher...

✓ Found 3 match(es):
─────────────────────────────────────────────────────
  Match #1:
    Position: 8
    Sequence: TAGC
    Context: ATGCATGCTAGCTAGCTAGC
```

---

## 🔬 Analysis Modes

### 1. Exact Pattern Matching
Uses finite automaton with KMP algorithm for O(n+m) time complexity.

**Use Case**: Find exact occurrences of a specific sequence

### 2. Approximate Matching
Employs Levenshtein distance to find similar patterns.

**Use Case**: Find patterns with mutations, insertions, or deletions

### 3. Known Motif Search
Pre-configured patterns for common biological motifs:
- **TATA Box** (TATAAA): Promoter region
- **CAAT Box** (GGCCAATCT): Transcription factor binding
- **GC Box** (GGGCGG): Gene regulation
- **Kozak Sequence** (GCCACCATGG): Translation initiation
- **Poly-A Signal** (AATAAA): mRNA processing

### 4. GC Content Analysis
Calculates the percentage of Guanine and Cytosine bases.

**Interpretation**:
- <40%: AT-rich region
- 40-60%: Balanced
- >60%: GC-rich region

### 5. Sequence Statistics
Provides complete nucleotide composition and identifies sequence type (DNA/RNA).

### 6. Pushdown Automaton Search
Uses stack-based automaton for:
- Palindromic sequences (RNA hairpin loops)
- Nested structures
- Context-free pattern matching

---

## 🧪 Sample Data

Create a sample file `example_dna.txt`:

```
ATGCTAGCTAGCTAGCTATAAAAGGCCAATCTGGGCGGAATAAAGCCACCATGG
CGCGCGCGATATATATGCGCGCGC
```

Test it:
```bash
./build/dna_analyzer example_dna.txt
```

---

## 🎨 CLI Features

- **Colored Output**: Syntax highlighting for better readability
- **Progress Indicators**: Visual feedback for long operations
- **Context Display**: Shows surrounding sequence for each match
- **Statistical Visualization**: ASCII-based charts and graphs
- **Professional Formatting**: Box-drawing characters and structured layout

---

## 🔍 Algorithm Details

### Finite Automaton (Exact Matching)
- **Algorithm**: Knuth-Morris-Pratt (KMP)
- **Time Complexity**: O(n + m)
- **Space Complexity**: O(m)
- **Use**: Efficient exact pattern matching

### Pushdown Automaton (Complex Patterns)
- **Structure**: States + Stack
- **Use Cases**:
  - Palindrome detection
  - Nested base pairing
  - RNA secondary structure prediction
- **Features**: Watson-Crick base pair validation (A-T/U, G-C)

### Approximate Matching
- **Algorithm**: Wagner-Fischer (Levenshtein Distance)
- **Time Complexity**: O(nm)
- **Configurable**: Edit distance threshold

---

## 📊 Performance

- Handles sequences up to millions of base pairs
- Linear time complexity for exact matching
- Efficient memory usage with automata
- Optimized with O2 compiler flags

---

## 🛠️ Extending the System

### Adding New Motifs

Edit `src/core/SequenceAnalyzer.cpp`:

```cpp
case 6:
    motifName = "Your Motif";
    return "YOURPATTERN";
```

### Custom Automata

Extend `FiniteAutomaton` or `PushdownAutomaton` classes to implement custom matching logic.

---

## 📝 Example Output

```
╔═══════════════════════════════════════════════════════════╗
║     DNA/RNA SEQUENCE ANALYZER - AUTOMATON ENGINE v1.0     ║
║     Powered by Finite & Pushdown Automata Technology      ║
╚═══════════════════════════════════════════════════════════╝

✓ Sequence loaded successfully!
  Length: 54 nucleotides
  Preview: ATGCTAGCTAGCTAGCTATAAAAGGCCAATCTGGGCGGAATAAAGCCACCATGG

═══ KNOWN MOTIF SEARCH ═══

⚙ Analyzing sequence for motifs...

✓ Found 4 motif occurrence(s):
  → Position: 16 | Match: TATAAA | Type: TATA Box
  → Position: 23 | Match: GGCCAATCT | Type: CAAT Box
  → Position: 32 | Match: GGGCGG | Type: GC Box
  → Position: 44 | Match: GCCACCATGG | Type: Kozak Sequence
```

---

## 🤝 Contributing

Contributions are welcome! Areas for improvement:
- Additional motif patterns
- More sophisticated PDA patterns
- Performance optimizations
- Unit tests
- GUI interface

---

## 📄 License

This project is open source and available for educational and research purposes.

---

## 👨‍💻 Author

Automaton-Based DNA/RNA Sequence Analyzer
Version 1.0 - 2024

---

## 🔗 References

- Knuth-Morris-Pratt Algorithm
- Pushdown Automata Theory
- DNA Motif Recognition
- Bioinformatics Pattern Matching