#include "CLI.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <sstream>
#include <fstream>

CLI::CLI() : analyzer(std::make_unique<SequenceAnalyzer>()) {}

std::string CLI::colorize(const std::string &text, Color color)
{
    const char *code = "";
    switch (color)
    {
    case Color::RED:
        code = "\033[31m";
        break;
    case Color::GREEN:
        code = "\033[32m";
        break;
    case Color::YELLOW:
        code = "\033[33m";
        break;
    case Color::BLUE:
        code = "\033[34m";
        break;
    case Color::MAGENTA:
        code = "\033[35m";
        break;
    case Color::CYAN:
        code = "\033[36m";
        break;
    case Color::WHITE:
        code = "\033[37m";
        break;
    case Color::BOLD:
        code = "\033[1m";
        break;
    default:
        code = "\033[0m";
        break;
    }
    return std::string(code) + text + "\033[0m";
}

void CLI::printBanner()
{
    std::cout << colorize("\n+===========================================================+\n", Color::CYAN);
    std::cout << colorize("|", Color::CYAN) << colorize("     DNA/RNA SEQUENCE ANALYZER - AUTOMATON ENGINE v1.0    ", Color::BOLD) << colorize("|\n", Color::CYAN);
    std::cout << colorize("|", Color::CYAN) << colorize("     Powered by Finite & Pushdown Automata Technology     ", Color::MAGENTA) << colorize("|\n", Color::CYAN);
    std::cout << colorize("+===========================================================+\n", Color::CYAN);
}

void CLI::printMenu()
{
    std::cout << "\n"
              << colorize("+-------------------------------------+", Color::BLUE) << "\n";
    std::cout << colorize("|", Color::BLUE) << colorize("         ANALYSIS OPTIONS            ", Color::BOLD) << colorize("|", Color::BLUE) << "\n";
    std::cout << colorize("+-------------------------------------+", Color::BLUE) << "\n";
    std::cout << colorize("|", Color::BLUE) << " 1. " << colorize("Exact Pattern Matching", Color::GREEN) << "        " << colorize("|", Color::BLUE) << "\n";
    std::cout << colorize("|", Color::BLUE) << " 2. " << colorize("Approximate Matching", Color::YELLOW) << "          " << colorize("|", Color::BLUE) << "\n";
    std::cout << colorize("|", Color::BLUE) << " 3. " << colorize("Known Motif Search", Color::MAGENTA) << "           " << colorize("|", Color::BLUE) << "\n";
    std::cout << colorize("|", Color::BLUE) << " 4. " << colorize("Comprehensive Statistics", Color::CYAN) << "      " << colorize("|", Color::BLUE) << "\n";
    std::cout << colorize("|", Color::BLUE) << " 5. " << colorize("Pushdown Automaton Search", Color::RED) << "      " << colorize("|", Color::BLUE) << "\n";
    std::cout << colorize("|", Color::BLUE) << " 6. " << colorize("Load New Sequence", Color::GREEN) << "            " << colorize("|", Color::BLUE) << "\n";
    std::cout << colorize("|", Color::BLUE) << " 0. " << colorize("Exit", Color::RED) << "                           " << colorize("|", Color::BLUE) << "\n";
    std::cout << colorize("+-------------------------------------+", Color::BLUE) << "\n";
}

void CLI::run()
{
    std::cout << "\n"
              << colorize("Enter DNA/RNA sequence (or 'file <filename>' to load from file): ", Color::CYAN);
    std::string input;
    std::getline(std::cin, input);

    if (input.substr(0, 5) == "file ")
    {
        std::string filename = input.substr(5);
        std::ifstream file(filename);
        if (!file.is_open())
        {
            std::cerr << colorize("Error: Could not open file", Color::RED) << std::endl;
            return;
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        currentSequence = buffer.str();
        currentSequence.erase(std::remove_if(currentSequence.begin(), currentSequence.end(), ::isspace), currentSequence.end());
    }
    else
    {
        currentSequence = input;
    }

    processSequence(currentSequence);
}

void CLI::processSequence(const std::string &sequence)
{
    currentSequence = sequence;

    // Regular sequence (not FASTA)
    analyzer->setSequence(currentSequence);

    std::cout << "\n"
              << colorize("+ Sequence loaded successfully!", Color::GREEN) << "\n";
    std::cout << colorize("  Length: ", Color::CYAN) << currentSequence.length() << " nucleotides\n";
    std::cout << colorize("  Preview: ", Color::CYAN) << currentSequence.substr(0, std::min((size_t)60, currentSequence.length()))
              << (currentSequence.length() > 60 ? "..." : "") << "\n";

    while (true)
    {
        printMenu();
        std::cout << "\n"
                  << colorize("Select option: ", Color::BOLD);

        int choice;
        std::cin >> choice;
        std::cin.ignore();

        switch (choice)
        {
        case 1:
            handleExactMatch();
            break;
        case 2:
            handleApproximateMatch();
            break;
        case 3:
            handleMotifSearch();
            break;
        case 4:
            handleStatistics();
            break;
        case 5:
            handlePushdownSearch();
            break;
        case 6:
            run();
            return;
        case 0:
            std::cout << "\n"
                      << colorize("Thank you for using DNA Analyzer! Goodbye.\n\n", Color::CYAN);
            return;
        default:
            std::cout << colorize("Invalid option. Please try again.\n", Color::RED);
        }
    }
}

void CLI::handleExactMatch()
{
    std::cout << "\n"
              << colorize("=== EXACT PATTERN MATCHING ===", Color::GREEN) << "\n";
    std::cout << colorize("Enter pattern to search: ", Color::CYAN);
    std::string pattern;
    std::getline(std::cin, pattern);

    std::cout << colorize("\n> Running automaton-based exact matcher...\n", Color::YELLOW);
    auto results = analyzer->exactMatch(pattern);
    displayResults(results, pattern);
}

void CLI::handleApproximateMatch()
{
    std::cout << "\n"
              << colorize("=== APPROXIMATE PATTERN MATCHING ===", Color::YELLOW) << "\n";
    std::cout << colorize("Enter pattern to search: ", Color::CYAN);
    std::string pattern;
    std::getline(std::cin, pattern);

    std::cout << colorize("Enter maximum edit distance (0-5): ", Color::CYAN);
    int maxDistance;
    std::cin >> maxDistance;
    std::cin.ignore();

    std::cout << colorize("\n> Running fuzzy automaton matcher...\n", Color::YELLOW);
    auto results = analyzer->approximateMatch(pattern, maxDistance);
    displayResults(results, pattern);
}

void CLI::handleMotifSearch()
{
    std::cout << "\n"
              << colorize("=== KNOWN MOTIF SEARCH ===", Color::MAGENTA) << "\n";
    std::cout << colorize("Available motifs:\n", Color::CYAN);
    std::cout << "  1. TATA Box (TATAAA)\n";
    std::cout << "  2. CAAT Box (GGCCAATCT)\n";
    std::cout << "  3. GC Box (GGGCGG)\n";
    std::cout << "  4. Kozak Sequence (GCCACCATGG)\n";
    std::cout << "  5. Poly-A Signal (AATAAA)\n";
    std::cout << colorize("\nSelect motif (1-5): ", Color::CYAN);

    int choice;
    std::cin >> choice;
    std::cin.ignore();

    auto results = analyzer->searchKnownMotifs(choice);
    std::cout << colorize("\n> Analyzing sequence for motifs...\n", Color::YELLOW);

    if (results.empty())
    {
        std::cout << colorize("\nX No motifs found.\n", Color::RED);
    }
    else
    {
        std::cout << colorize("\n+ Found " + std::to_string(results.size()) + " motif occurrence(s):\n", Color::GREEN);
        for (const auto &result : results)
        {
            std::cout << colorize("  -> Position: ", Color::CYAN) << result.position
                      << colorize(" | Match: ", Color::WHITE) << result.matchedSequence
                      << colorize(" | Type: ", Color::MAGENTA) << result.motifType << "\n";
        }
    }
}

void CLI::handleStatistics()
{
    std::cout << "\n"
              << colorize("===========================================================", Color::CYAN) << "\n";
    std::cout << colorize("           COMPREHENSIVE SEQUENCE STATISTICS              ", Color::BOLD) << "\n";
    std::cout << colorize("===========================================================", Color::CYAN) << "\n";

    auto stats = analyzer->getStatistics();

    // Sequence Type
    std::cout << "\n"
              << colorize(">> Sequence Type: ", Color::BOLD);
    if (stats.uracilCount > 0)
    {
        std::cout << colorize("RNA", Color::MAGENTA) << "\n";
    }
    else
    {
        std::cout << colorize("DNA", Color::GREEN) << "\n";
    }

    // Nucleotide Composition
    std::cout << "\n"
              << colorize("-----------------------------------------------------------", Color::BLUE) << "\n";
    std::cout << colorize("NUCLEOTIDE COMPOSITION", Color::BOLD) << "\n";
    std::cout << colorize("-----------------------------------------------------------", Color::BLUE) << "\n\n";

    std::cout << colorize("  Adenine  (A): ", Color::GREEN) << std::setw(8) << stats.adenineCount
              << " (" << std::fixed << std::setprecision(2) << stats.adeninePercent << "%)\n";
    std::cout << colorize("  Thymine  (T): ", Color::RED) << std::setw(8) << stats.thymineCount
              << " (" << stats.thyminePercent << "%)\n";
    std::cout << colorize("  Guanine  (G): ", Color::YELLOW) << std::setw(8) << stats.guanineCount
              << " (" << stats.guaninePercent << "%)\n";
    std::cout << colorize("  Cytosine (C): ", Color::CYAN) << std::setw(8) << stats.cytosineCount
              << " (" << stats.cytosinePercent << "%)\n";

    if (stats.uracilCount > 0)
    {
        std::cout << colorize("  Uracil   (U): ", Color::MAGENTA) << std::setw(8) << stats.uracilCount
                  << " (" << stats.uracilPercent << "%)\n";
    }

    // GC Content Analysis
    std::cout << "\n"
              << colorize("-----------------------------------------------------------", Color::BLUE) << "\n";
    std::cout << colorize("GC CONTENT ANALYSIS", Color::BOLD) << "\n";
    std::cout << colorize("-----------------------------------------------------------", Color::BLUE) << "\n\n";

    std::cout << colorize("  GC Content: ", Color::BOLD) << stats.gcContent << "%\n\n";

    // Visual bar
    int barLength = 50;
    int filled = (stats.gcContent / 100.0) * barLength;
    std::cout << "  [";
    for (int i = 0; i < barLength; ++i)
    {
        if (i < filled)
            std::cout << colorize("#", Color::GREEN);
        else
            std::cout << colorize(".", Color::WHITE);
    }
    std::cout << "]\n\n";

    // GC Content interpretation
    if (stats.gcContent < 40)
    {
        std::cout << colorize("  [i] Classification: ", Color::YELLOW) << "AT-rich region (low GC content)\n";
        std::cout << colorize("      Characteristics: ", Color::WHITE) << "Typically found in intergenic regions,\n";
        std::cout << colorize("                        ", Color::WHITE) << "less stable DNA structure\n";
    }
    else if (stats.gcContent > 60)
    {
        std::cout << colorize("  [i] Classification: ", Color::CYAN) << "GC-rich region (high GC content)\n";
        std::cout << colorize("      Characteristics: ", Color::WHITE) << "Often found in gene-rich regions,\n";
        std::cout << colorize("                        ", Color::WHITE) << "more stable DNA structure\n";
    }
    else
    {
        std::cout << colorize("  [i] Classification: ", Color::GREEN) << "Balanced GC content\n";
        std::cout << colorize("      Characteristics: ", Color::WHITE) << "Typical for many coding regions\n";
    }

    // Motif Detection Results
    if (!stats.motifs.empty())
    {
        std::cout << "\n"
                  << colorize("-----------------------------------------------------------", Color::BLUE) << "\n";
        std::cout << colorize("DETECTED MOTIFS", Color::BOLD) << "\n";
        std::cout << colorize("-----------------------------------------------------------", Color::BLUE) << "\n\n";

        for (const auto &motif : stats.motifs)
        {
            std::cout << colorize("  > " + motif.motifName, Color::MAGENTA) << "\n";
            std::cout << colorize("    Pattern: ", Color::CYAN) << motif.motifPattern << "\n";
            std::cout << colorize("    Occurrences: ", Color::GREEN) << motif.count << "\n";

            // Show first few positions
            std::cout << colorize("    Positions: ", Color::YELLOW);
            int displayCount = std::min(5, (int)motif.positions.size());
            for (int i = 0; i < displayCount; ++i)
            {
                std::cout << motif.positions[i];
                if (i < displayCount - 1)
                    std::cout << ", ";
            }
            if (motif.positions.size() > 5)
            {
                std::cout << " ... (+" << (motif.positions.size() - 5) << " more)";
            }
            std::cout << "\n\n";
        }
    }
    else
    {
        std::cout << "\n"
                  << colorize("-----------------------------------------------------------", Color::BLUE) << "\n";
        std::cout << colorize("DETECTED MOTIFS", Color::BOLD) << "\n";
        std::cout << colorize("-----------------------------------------------------------", Color::BLUE) << "\n\n";
        std::cout << colorize("  No known motifs detected in this sequence.\n", Color::YELLOW);
    }

    std::cout << "\n"
              << colorize("===========================================================", Color::CYAN) << "\n\n";
}

void CLI::handlePushdownSearch()
{
    std::cout << "\n"
              << colorize("=== PUSHDOWN AUTOMATON SEARCH ===", Color::RED) << "\n";
    std::cout << colorize("This mode uses stack-based automaton for complex pattern matching.\n", Color::YELLOW);
    std::cout << colorize("Enter pattern (supports nested structures): ", Color::CYAN);
    std::string pattern;
    std::getline(std::cin, pattern);

    std::cout << colorize("\n> Running pushdown automaton with stack memory...\n", Color::YELLOW);
    auto results = analyzer->pushdownSearch(pattern);
    displayResults(results, pattern);
}

void CLI::displayResults(const std::vector<MatchResult> &results, const std::string &pattern)
{
    if (results.empty())
    {
        std::cout << colorize("\nX No matches found.\n", Color::RED);
        return;
    }

    std::cout << colorize("\n+ Found " + std::to_string(results.size()) + " match(es):\n", Color::GREEN);
    std::cout << colorize("-----------------------------------------------------\n", Color::BLUE);

    int displayCount = std::min((int)results.size(), 10);
    for (int i = 0; i < displayCount; ++i)
    {
        const auto &result = results[i];
        std::cout << colorize("  Match #" + std::to_string(i + 1) + ":", Color::BOLD) << "\n";
        std::cout << colorize("    Position: ", Color::CYAN) << result.position << "\n";
        std::cout << colorize("    Sequence: ", Color::WHITE) << result.matchedSequence << "\n";

        if (result.editDistance > 0)
        {
            std::cout << colorize("    Edit Distance: ", Color::YELLOW) << result.editDistance << "\n";
        }

        // Context
        int contextSize = 10;
        int start = std::max(0, result.position - contextSize);
        int end = std::min((int)currentSequence.length(), result.position + (int)result.matchedSequence.length() + contextSize);

        std::cout << colorize("    Context: ", Color::MAGENTA);
        std::cout << currentSequence.substr(start, result.position - start);
        std::cout << colorize(result.matchedSequence, Color::GREEN);
        std::cout << currentSequence.substr(result.position + result.matchedSequence.length(),
                                            end - (result.position + result.matchedSequence.length()));
        std::cout << "\n\n";
    }

    if (results.size() > displayCount)
    {
        std::cout << colorize("  ... and " + std::to_string(results.size() - displayCount) + " more matches.\n", Color::YELLOW);
    }

    std::cout << colorize("-----------------------------------------------------\n", Color::BLUE);
}

void CLI::printProgressBar(int current, int total, const std::string &label)
{
    float progress = (float)current / total;
    int barWidth = 40;

    std::cout << "\r" << colorize(label, Color::CYAN) << " [";
    int pos = barWidth * progress;
    for (int i = 0; i < barWidth; ++i)
    {
        if (i < pos)
            std::cout << colorize("#", Color::GREEN);
        else if (i == pos)
            std::cout << colorize(">", Color::YELLOW);
        else
            std::cout << colorize(".", Color::WHITE);
    }
    std::cout << "] " << int(progress * 100.0) << "%" << std::flush;
}