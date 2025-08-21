#pragma once
#include <unordered_map>
#include "models.h"

float computeRBU(Pattern pattern);
float computeUmin(Pattern pattern);
unsigned int computeSE(Pattern pattern, std::unordered_map<unsigned int, Sequence> sequences);
unsigned int computeSLIP(Pattern pattern);