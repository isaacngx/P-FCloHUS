#include "pattern_operations.h"
#include "metrics.h"
#include <iostream>
#include <limits>
#include <boost/algorithm/string.hpp>
#include <vector>

// Stub implementations - will be moved from utils.cpp
std::unordered_map<unsigned int, std::shared_ptr<Pattern>> construct_siduls(
    std::unordered_map<unsigned int, std::shared_ptr<Sequence>> sequences
) {
    // TODO: Move implementation from utils.cpp
    std::unordered_map<unsigned int, std::shared_ptr<Pattern>> sidulItems;
    return sidulItems;
}

std::unordered_map<unsigned int, std::shared_ptr<Sequence>> WPS_by_LRU_and_Support(
    std::unordered_map<unsigned int, std::shared_ptr<Sequence>> sequences,
    std::unordered_map<unsigned int, std::shared_ptr<Pattern>> sidulItems,
    float MIN_SUPP,
    float MIN_UTILITY
) {
    // TODO: Move implementation from utils.cpp
    return sequences;
}

std::shared_ptr<Pattern> construct_i_ext(
    std::shared_ptr<Pattern> pattern,
    std::shared_ptr<Pattern> item, 
    std::unordered_map<unsigned int, std::shared_ptr<Sequence>> sequences
) {
    // TODO: Move implementation from utils.cpp
    return std::make_shared<Pattern>();
}

std::shared_ptr<Pattern> construct_s_ext(
    std::shared_ptr<Pattern> pattern,
    std::shared_ptr<Pattern> item, 
    std::unordered_map<unsigned int, std::shared_ptr<Sequence>> sequences
) {
    // TODO: Move implementation from utils.cpp
    return std::make_shared<Pattern>();
}

bool isContainedBy(std::string superPatternName, std::string subPatternName) {
    std::vector<std::string> superPattern, subPattern;
    boost::split(superPattern, superPatternName, boost::is_any_of(" "));
    boost::split(subPattern, subPatternName, boost::is_any_of(" "));
    unsigned int pos = 0;
    for (auto c : superPattern) {
        if (subPattern.size() > pos && subPattern[pos] == c) ++pos;
    }
    return pos == subPattern.size();
}