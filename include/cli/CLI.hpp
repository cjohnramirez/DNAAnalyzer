#ifndef CLI_HPP
#define CLI_HPP

#include "../core/SequenceAnalyzer.hpp"
#include <string>
#include <memory>

class CLI {
public:
    enum class Color {
        RESET,
        RED,
        GREEN,
        YELLOW,
        BLUE,
        MAGENTA,
        CYAN,
        WHITE,
        BOLD
    };

    CLI();
    void run();
    void printBanner();
    void printMenu();
    void processSequence(const std::string& sequence);
    std::string colorize(const std::string& text, Color color);

private:
    std::unique_ptr<SequenceAnalyzer> analyzer;
    std::string currentSequence;
    
    void handleExactMatch();
    void handleApproximateMatch();
    void handleMotifSearch();
    void handleStatistics();
    void handlePushdownSearch();
    void displayResults(const std::vector<MatchResult>& results, const std::string& pattern);
    void printProgressBar(int current, int total, const std::string& label);
};

#endif // CLI_HPP