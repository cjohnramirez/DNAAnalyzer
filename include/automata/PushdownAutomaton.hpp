#ifndef PUSHDOWN_AUTOMATON_HPP
#define PUSHDOWN_AUTOMATON_HPP

#include <string>
#include <vector>
#include <stack>
#include <unordered_map>

struct MatchResult;

class PushdownAutomaton {
public:
    PushdownAutomaton();
    ~PushdownAutomaton();
    
    std::vector<MatchResult> search(const std::string& text, const std::string& pattern);
    
private:
    struct PDAState {
        int id;
        bool isAccepting;
    };
    
    enum class StackSymbol {
        BOTTOM,
        A, T, G, C, U,
        MARKER
    };
    
    std::stack<StackSymbol> stack;
    int currentState;
    
    void reset();
    bool processInput(char input, const std::string& pattern, int patternIndex);
    StackSymbol charToSymbol(char c);
    bool matchWithStack(const std::string& text, int start, const std::string& pattern);
    bool checkPalindrome(const std::string& sequence);
    bool checkNestedStructure(const std::string& sequence);
};

#endif // PUSHDOWN_AUTOMATON_HPP