#include "cli/CLI.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

int main(int argc, char* argv[]) {
    CLI cli;
    cli.printBanner();

    if (argc > 1) {
        // File mode
        std::string filename = argv[1];
        std::ifstream file(filename);
        
        if (!file.is_open()) {
            std::cerr << cli.colorize("Error: Could not open file: " + filename, CLI::Color::RED) << std::endl;
            return 1;
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string sequence = buffer.str();
        
        // Remove newlines and whitespace
        sequence.erase(std::remove_if(sequence.begin(), sequence.end(), ::isspace), sequence.end());
        
        cli.processSequence(sequence);
    } else {
        // Interactive mode
        cli.run();
    }

    return 0;
}