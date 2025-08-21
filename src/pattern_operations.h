#pragma once
#include <unordered_map>
#include <memory>
#include <string>
#include "models.h"

std::unordered_map<unsigned int, std::shared_ptr<Pattern>> construct_siduls(
    std::unordered_map<unsigned int, std::shared_ptr<Sequence>> sequences
);

std::unordered_map<unsigned int, std::shared_ptr<Sequence>> WPS_by_LRU_and_Support(
    std::unordered_map<unsigned int, std::shared_ptr<Sequence>> sequences,
    std::unordered_map<unsigned int, std::shared_ptr<Pattern>> sidulItems,
    float MIN_SUPP,
    float MIN_UTILITY
);

std::shared_ptr<Pattern> construct_i_ext(
    std::shared_ptr<Pattern> pattern,
    std::shared_ptr<Pattern> item, 
    std::unordered_map<unsigned int, std::shared_ptr<Sequence>> sequences
);

std::shared_ptr<Pattern> construct_s_ext(
    std::shared_ptr<Pattern> pattern,
    std::shared_ptr<Pattern> item, 
    std::unordered_map<unsigned int, std::shared_ptr<Sequence>> sequences
);

bool isContainedBy(std::string superPatternName, std::string subPatternName);