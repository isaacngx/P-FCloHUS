#pragma once
#include "file_io.h"
#include "metrics.h"
#include "pattern_operations.h"

/*
    Utility functions for showing certain objects' information
*/
void print_sequences(std::unordered_map<int, Sequence> sequences);
void print_pattern(Pattern pattern);
void print_siduls(std::unordered_map<int, Pattern> sidulItems);
