#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include "models.h"

const std::string SEQUENCES_FILE = "sequences.csv";
const std::string UTILITIES_FILE = "utilities.csv";
const int END_ITEMSET = -1;
const int END_SEQUENCE = -2;

std::unordered_map<unsigned int, std::shared_ptr<Sequence>> readInputData(std::string inputDataPath);