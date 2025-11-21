#ifndef SEQUENCE_ANALYZER_HPP
#define SEQUENCE_ANALYZER_HPP

#include "../automata/FiniteAutomaton.hpp"
#include "../automata/PushdownAutomaton.hpp"
#include <string>
#include <vector>
#include <memory>

struct MatchResult {
    int position;
    std::string matchedSequence;
    int editDistance;
    std::string motifType;
};

struct MotifOccurrence {
    std::string motifName;
    std::string motifPattern;
    int count;
    std::vector<int> positions;
};

struct SequenceStatistics {
    int adenineCount;
    int thymineCount;
    int guanineCount;
    int cytosineCount;
    int uracilCount;
    double adeninePercent;
    double thyminePercent;
    double guaninePercent;
    double cytosinePercent;
    double uracilPercent;
    int totalLength;
    double gcContent;
    std::vector<MotifOccurrence> motifs;
};

class SequenceAnalyzer {
public:
    SequenceAnalyzer();
    ~SequenceAnalyzer();
    
    void setSequence(const std::string& sequence);
    std::vector<MatchResult> exactMatch(const std::string& pattern);
    std::vector<MatchResult> approximateMatch(const std::string& pattern, int maxDistance);
    std::vector<MatchResult> searchKnownMotifs(int motifType);
    std::vector<MatchResult> pushdownSearch(const std::string& pattern);
    
    double calculateGCContent() const;
    SequenceStatistics getStatistics() const;

private:
    std::string sequence;
    std::unique_ptr<FiniteAutomaton> finiteAutomaton;
    std::unique_ptr<PushdownAutomaton> pushdownAutomaton;
    
    std::vector<MatchResult> kmpSearch(const std::string& pattern);
    std::vector<MatchResult> fuzzySearch(const std::string& pattern, int maxDistance);
    std::vector<int> computeLPSArray(const std::string& pattern);
    int editDistance(const std::string& s1, const std::string& s2);
    std::string getMotifPattern(int motifType, std::string& motifName) const;
};

#endif // SEQUENCE_ANALYZER_HPP