#include "metrics.h"
#include <numeric>

float computeRBU(Pattern pattern) {
    return std::accumulate(pattern.siduls.begin(), pattern.siduls.end(), 0.0f, 
        [](float sum, const auto& seq) {
            return sum + seq.second.back()->utility + seq.second.back()->rem;
        });
}

float computeUmin(Pattern pattern) {
    return std::accumulate(pattern.siduls.begin(), pattern.siduls.end(), 0.0f,
        [](float sum, const auto& seq) {
            return sum + seq.second[0]->utility;
        });
}

unsigned int computeSE(Pattern pattern, std::unordered_map<unsigned int, Sequence> sequences) {
    unsigned int patternSE = 0;
    /*
        seq.second[0].position+1 is because position starts with 0, not 1
    */
    for (auto seq : pattern.siduls) {
        patternSE += (sequences[seq.first].size - (seq.second[0]->position+1) + 1);
    }
    return patternSE;
}

unsigned int computeSLIP(Pattern pattern) {
    unsigned int patternSLIP = 0;
    for (auto seq : pattern.siduls) {
        patternSLIP += seq.second.size();
    }
    return patternSLIP;
}