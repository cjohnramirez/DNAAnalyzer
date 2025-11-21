#ifndef FINITE_AUTOMATON_HPP
#define FINITE_AUTOMATON_HPP

#include <string>
#include <vector>
#include <unordered_map>

struct MatchResult;

class FiniteAutomaton {
public:
    FiniteAutomaton();
    ~FiniteAutomaton();
    
    void buildAutomaton(const std::string& pattern);
    std::vector<MatchResult> match(const std::string& text);
    
private:
    struct State {
        int id;
        bool isFinal;
        std::unordered_map<char, int> transitions;
    };
    
    std::vector<State> states;
    std::string pattern;
    int numStates;
    
    void buildKMPAutomaton();
    int getNextState(int currentState, char input);
};

#endif // FINITE_AUTOMATON_HPP