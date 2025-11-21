#include "PushdownAutomaton.hpp"
#include "../core/SequenceAnalyzer.hpp"

PushdownAutomaton::PushdownAutomaton() : currentState(0) {}

PushdownAutomaton::~PushdownAutomaton() = default;

void PushdownAutomaton::reset() {
    while (!stack.empty()) {
        stack.pop();
    }
    stack.push(StackSymbol::BOTTOM);
    currentState = 0;
}

PushdownAutomaton::StackSymbol PushdownAutomaton::charToSymbol(char c) {
    switch (c) {
        case 'A': return StackSymbol::A;
        case 'T': return StackSymbol::T;
        case 'G': return StackSymbol::G;
        case 'C': return StackSymbol::C;
        case 'U': return StackSymbol::U;
        default: return StackSymbol::BOTTOM;
    }
}

std::vector<MatchResult> PushdownAutomaton::search(const std::string& text, const std::string& pattern) {
    std::vector<MatchResult> results;
    
    // Use pushdown automaton to find pattern matches with stack-based validation
    // This is particularly useful for finding palindromic sequences or nested structures
    
    int n = text.length();
    int m = pattern.length();
    
    for (int i = 0; i <= n - m; ++i) {
        reset();
        if (matchWithStack(text, i, pattern)) {
            MatchResult result;
            result.position = i;
            result.matchedSequence = text.substr(i, m);
            result.editDistance = 0;
            results.push_back(result);
        }
    }
    
    // Also check for palindromic sequences (useful for finding hairpin loops in RNA)
    for (int i = 0; i < n; ++i) {
        for (int len = 4; len <= std::min(20, n - i); len += 2) {
            std::string substring = text.substr(i, len);
            if (checkPalindrome(substring)) {
                MatchResult result;
                result.position = i;
                result.matchedSequence = substring;
                result.editDistance = 0;
                result.motifType = "Palindrome (potential hairpin)";
                
                // Avoid duplicates
                bool isDuplicate = false;
                for (const auto& r : results) {
                    if (r.position == result.position && r.matchedSequence == result.matchedSequence) {
                        isDuplicate = true;
                        break;
                    }
                }
                
                if (!isDuplicate && pattern.empty()) {
                    results.push_back(result);
                }
            }
        }
    }
    
    return results;
}

bool PushdownAutomaton::matchWithStack(const std::string& text, int start, const std::string& pattern) {
    // Push pattern symbols onto stack and verify match
    for (size_t i = 0; i < pattern.length(); ++i) {
        if (start + i >= text.length()) return false;
        
        char textChar = text[start + i];
        char patternChar = pattern[i];
        
        if (textChar != patternChar) {
            return false;
        }
        
        stack.push(charToSymbol(textChar));
    }
    
    // Pattern matched successfully
    return true;
}

bool PushdownAutomaton::checkPalindrome(const std::string& sequence) {
    int n = sequence.length();
    if (n < 2) return false;
    
    reset();
    
    // Push first half onto stack
    int mid = n / 2;
    for (int i = 0; i < mid; ++i) {
        stack.push(charToSymbol(sequence[i]));
    }
    
    // Compare second half with stack (accounting for complement base pairing)
    int start = (n % 2 == 0) ? mid : mid + 1;
    for (int i = start; i < n; ++i) {
        if (stack.top() == StackSymbol::BOTTOM) return false;
        
        StackSymbol expected = stack.top();
        StackSymbol actual = charToSymbol(sequence[i]);
        
        // Check for Watson-Crick base pairing (A-T/U and G-C)
        bool validPair = false;
        if ((expected == StackSymbol::A && (actual == StackSymbol::T || actual == StackSymbol::U)) ||
            ((expected == StackSymbol::T || expected == StackSymbol::U) && actual == StackSymbol::A) ||
            (expected == StackSymbol::G && actual == StackSymbol::C) ||
            (expected == StackSymbol::C && actual == StackSymbol::G)) {
            validPair = true;
        }
        
        if (!validPair) return false;
        stack.pop();
    }
    
    return true;
}

bool PushdownAutomaton::checkNestedStructure(const std::string& sequence) {
    reset();
    
    // Check for nested base-paired structures
    for (char c : sequence) {
        StackSymbol sym = charToSymbol(c);
        
        if (!stack.empty() && stack.top() != StackSymbol::BOTTOM) {
            StackSymbol top = stack.top();
            
            // Check for complementary base pairs
            bool isPair = false;
            if ((top == StackSymbol::A && (sym == StackSymbol::T || sym == StackSymbol::U)) ||
                ((top == StackSymbol::T || top == StackSymbol::U) && sym == StackSymbol::A) ||
                (top == StackSymbol::G && sym == StackSymbol::C) ||
                (top == StackSymbol::C && sym == StackSymbol::G)) {
                isPair = true;
            }
            
            if (isPair) {
                stack.pop();
                continue;
            }
        }
        
        stack.push(sym);
    }
    
    // Valid nested structure if stack only has bottom marker
    return stack.size() == 1 && stack.top() == StackSymbol::BOTTOM;
}

bool PushdownAutomaton::processInput(char input, const std::string& pattern, int patternIndex) {
    if (patternIndex >= pattern.length()) {
        return true;
    }
    
    if (input == pattern[patternIndex]) {
        stack.push(charToSymbol(input));
        return true;
    }
    
    return false;
}