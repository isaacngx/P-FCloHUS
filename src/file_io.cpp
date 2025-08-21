#include "file_io.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <boost/algorithm/string.hpp>

std::unordered_map<unsigned int, std::shared_ptr<Sequence>> readInputData(std::string inputDataPath) {
    std::unordered_map<unsigned int, std::shared_ptr<Sequence>> sequences;

    std::fstream sequencesFile (inputDataPath + "/" + SEQUENCES_FILE);
    std::fstream utilitiesFile (inputDataPath + "/" + UTILITIES_FILE);

    unsigned int seqID = 0;
    std::string line;
    std::vector<std::string> tokens;

    while (std::getline(sequencesFile, line)) {
        std::shared_ptr<Sequence> sequence = std::make_shared<Sequence>();
        boost::split(tokens, line, boost::is_any_of("\t"));
        for (int i = 0; i < tokens.size(); i++) {
            int item = std::stoi(tokens[i]);
            if (item == END_ITEMSET || item == END_SEQUENCE) ++sequence->size;
            sequence->items.push_back(std::make_shared<Item>(item));
        }
        sequences[seqID] = sequence;

        ++seqID;
    }

    seqID = 0;
    while (std::getline(utilitiesFile, line)) {

        unsigned int itemIdx = 0;
        boost::split(tokens, line, boost::is_any_of("\t"));
        for (auto const& token : tokens) {
            float itemUtility = std::stof(token);
            sequences[seqID]->items[itemIdx]->utility = itemUtility;
            sequences[seqID]->utility += itemUtility;
            ++itemIdx;
        }

        ++seqID;
    }

    return sequences;
}