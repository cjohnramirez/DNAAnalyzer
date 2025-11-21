#include "FiniteAutomaton.hpp"
#include "../core/SequenceAnalyzer.hpp"
#include <algorithm>

FiniteAutomaton::FiniteAutomaton() : numStates(0) {}

FiniteAutomaton::~FiniteAutomaton() = default;

void FiniteAutomaton::buildAutomaton(const std::string& pat) {
    pattern = pat;
    numStates = pattern.length() + 1;
    states.clear();
    states.resize(numStates);
    
    // Initialize states
    for (int i = 0; i < numStates; ++i) {
        states[i].id = i;
        states[i].isFinal = (i == numStates - 1);
    }
    
    buildKMPAutomaton();
}

void FiniteAutomaton::buildKMPAutomaton() {
    // Build transition function based on KMP algorithm
    const char alphabet[] = {'A', 'T', 'G', 'C', 'U'};
    
    for (int state = 0; state < numStates; ++state) {
        for (char c : alphabet) {
            int nextState = getNextState(state, c);
            states[state].transitions[c] = nextState;
        }
    }
}

int FiniteAutomaton::getNextState(int currentState, char input) {
    // If we're at a non-final state and the input matches the expected character
    if (currentState < pattern.length() && input == pattern[currentState]) {
        return currentState + 1;
    }
    
    // Otherwise, find the longest proper suffix that matches a prefix
    for (int ns = currentState; ns > 0; ns--) {
        if (pattern[ns - 1] == input) {
            bool match = true;
            for (int i = 0; i < ns - 1; i++) {
                if (pattern[i] != pattern[currentState - ns + 1 + i]) {
                    match = false;
                    break;
                }
            }
            if (match) return ns;
        }
    }
    
    return 0;
}

std::vector<MatchResult> FiniteAutomaton::match(const std::string& text) {
    std::vector<MatchResult> results;
    int currentState = 0;
    
    for (size_t i = 0; i < text.length(); ++i) {
        char c = text[i];
        
        // Get next state from transition table
        auto it = states[currentState].transitions.find(c);
        if (it != states[currentState].transitions.end()) {
            currentState = it->second;
        } else {
            currentState = 0;
            // Try again with current character
            auto it2 = states[currentState].transitions.find(c);
            if (it2 != states[currentState].transitions.end()) {
                currentState = it2->second;
            }
        }
        
        // Check if we reached a final state
        if (states[currentState].isFinal) {
            MatchResult result;
            result.position = i - pattern.length() + 1;
            result.matchedSequence = pattern;
            result.editDistance = 0;
            results.push_back(result);
            
            // Continue searching for overlapping matches
            currentState = 0;
        }
    }
    
    return results;
}