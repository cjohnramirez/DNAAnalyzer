#include "SequenceAnalyzer.hpp"
#include <algorithm>
#include <cctype>

SequenceAnalyzer::SequenceAnalyzer() 
    : finiteAutomaton(std::make_unique<FiniteAutomaton>()),
      pushdownAutomaton(std::make_unique<PushdownAutomaton>()) {}

SequenceAnalyzer::~SequenceAnalyzer() = default;

void SequenceAnalyzer::setSequence(const std::string& seq) {
    sequence = seq;
    std::transform(sequence.begin(), sequence.end(), sequence.begin(), ::toupper);
}

std::vector<MatchResult> SequenceAnalyzer::exactMatch(const std::string& pattern) {
    std::string upperPattern = pattern;
    std::transform(upperPattern.begin(), upperPattern.end(), upperPattern.begin(), ::toupper);
    
    // Use finite automaton for exact matching
    finiteAutomaton->buildAutomaton(upperPattern);
    return finiteAutomaton->match(sequence);
}

std::vector<MatchResult> SequenceAnalyzer::approximateMatch(const std::string& pattern, int maxDistance) {
    return fuzzySearch(pattern, maxDistance);
}

std::vector<MatchResult> SequenceAnalyzer::searchKnownMotifs(int motifType) {
    std::string motifName;
    std::string pattern = getMotifPattern(motifType, motifName);
    
    auto results = exactMatch(pattern);
    for (auto& result : results) {
        result.motifType = motifName;
    }
    
    return results;
}

std::vector<MatchResult> SequenceAnalyzer::pushdownSearch(const std::string& pattern) {
    std::string upperPattern = pattern;
    std::transform(upperPattern.begin(), upperPattern.end(), upperPattern.begin(), ::toupper);
    
    return pushdownAutomaton->search(sequence, upperPattern);
}

std::vector<MatchResult> SequenceAnalyzer::kmpSearch(const std::string& pattern) {
    std::vector<MatchResult> results;
    std::vector<int> lps = computeLPSArray(pattern);
    
    int n = sequence.length();
    int m = pattern.length();
    int i = 0, j = 0;
    
    while (i < n) {
        if (sequence[i] == pattern[j]) {
            i++;
            j++;
        }
        
        if (j == m) {
            MatchResult result;
            result.position = i - j;
            result.matchedSequence = pattern;
            result.editDistance = 0;
            results.push_back(result);
            j = lps[j - 1];
        } else if (i < n && sequence[i] != pattern[j]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }
    
    return results;
}

std::vector<int> SequenceAnalyzer::computeLPSArray(const std::string& pattern) {
    int m = pattern.length();
    std::vector<int> lps(m, 0);
    int len = 0;
    int i = 1;
    
    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
    
    return lps;
}

std::vector<MatchResult> SequenceAnalyzer::fuzzySearch(const std::string& pattern, int maxDistance) {
    std::vector<MatchResult> results;
    std::string upperPattern = pattern;
    std::transform(upperPattern.begin(), upperPattern.end(), upperPattern.begin(), ::toupper);
    
    int n = sequence.length();
    int m = upperPattern.length();
    
    for (int i = 0; i <= n - m; ++i) {
        std::string substring = sequence.substr(i, m);
        int dist = editDistance(substring, upperPattern);
        
        if (dist <= maxDistance) {
            MatchResult result;
            result.position = i;
            result.matchedSequence = substring;
            result.editDistance = dist;
            results.push_back(result);
        }
    }
    
    return results;
}

int SequenceAnalyzer::editDistance(const std::string& s1, const std::string& s2) {
    int m = s1.length();
    int n = s2.length();
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1));
    
    for (int i = 0; i <= m; ++i) dp[i][0] = i;
    for (int j = 0; j <= n; ++j) dp[0][j] = j;
    
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                dp[i][j] = 1 + std::min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
            }
        }
    }
    
    return dp[m][n];
}

double SequenceAnalyzer::calculateGCContent() const {
    if (sequence.empty()) return 0.0;
    
    int gcCount = 0;
    for (char c : sequence) {
        if (c == 'G' || c == 'C') {
            gcCount++;
        }
    }
    
    return (gcCount * 100.0) / sequence.length();
}

SequenceStatistics SequenceAnalyzer::getStatistics() const {
    SequenceStatistics stats = {0};
    stats.totalLength = sequence.length();
    
    // Count nucleotides
    for (char c : sequence) {
        switch (c) {
            case 'A': stats.adenineCount++; break;
            case 'T': stats.thymineCount++; break;
            case 'G': stats.guanineCount++; break;
            case 'C': stats.cytosineCount++; break;
            case 'U': stats.uracilCount++; break;
        }
    }
    
    // Calculate percentages
    if (stats.totalLength > 0) {
        stats.adeninePercent = (stats.adenineCount * 100.0) / stats.totalLength;
        stats.thyminePercent = (stats.thymineCount * 100.0) / stats.totalLength;
        stats.guaninePercent = (stats.guanineCount * 100.0) / stats.totalLength;
        stats.cytosinePercent = (stats.cytosineCount * 100.0) / stats.totalLength;
        stats.uracilPercent = (stats.uracilCount * 100.0) / stats.totalLength;
    }
    
    // Calculate GC content
    stats.gcContent = calculateGCContent();
    
    // Search for all known motifs
    std::vector<std::pair<int, std::string>> motifPatterns = {
        {1, "TATA Box"},
        {2, "CAAT Box"},
        {3, "GC Box"},
        {4, "Kozak Sequence"},
        {5, "Poly-A Signal"}
    };
    
    for (const auto& [motifType, motifName] : motifPatterns) {
        std::string motifNameCopy = motifName;
        std::string pattern = getMotifPattern(motifType, motifNameCopy);
        
        // Search for this motif
        std::string upperPattern = pattern;
        std::transform(upperPattern.begin(), upperPattern.end(), upperPattern.begin(), ::toupper);
        
        MotifOccurrence motif;
        motif.motifName = motifName;
        motif.motifPattern = pattern;
        motif.count = 0;
        
        // Simple pattern search
        size_t pos = 0;
        while ((pos = sequence.find(upperPattern, pos)) != std::string::npos) {
            motif.positions.push_back(pos);
            motif.count++;
            pos++;
        }
        
        // Only add motifs that were found
        if (motif.count > 0) {
            stats.motifs.push_back(motif);
        }
    }
    
    return stats;
}

std::string SequenceAnalyzer::getMotifPattern(int motifType, std::string& motifName) const {
    switch (motifType) {
        case 1:
            motifName = "TATA Box";
            return "TATAAA";
        case 2:
            motifName = "CAAT Box";
            return "GGCCAATCT";
        case 3:
            motifName = "GC Box";
            return "GGGCGG";
        case 4:
            motifName = "Kozak Sequence";
            return "GCCACCATGG";
        case 5:
            motifName = "Poly-A Signal";
            return "AATAAA";
        default:
            motifName = "Unknown";
            return "";
    }
}