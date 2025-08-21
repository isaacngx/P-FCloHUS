/*
    FCHUPatterns are partitioned by both the support and the max size
    of sequences that share the same support.

    When there's a new candidate pattern that its size is bigger than
    the max size of the list whose support is equal to the candidate,
    skip checking since its obviously a new close pattern (it does not
    have superpatterns with the same support). Otherwise, we need to
    scan the list to check for both conditions.
*/
#include <iostream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <unordered_set>
#include "omp.h"
#include "utils.h"

// Forward declarations
struct PatternClosureResult {
    bool isClosed;
    bool isPruned;
    bool do_s_ext;
};

PatternClosureResult checkPatternClosure(
    std::shared_ptr<Pattern> pattern,
    std::unordered_map<unsigned int, FCloSublist> &FCHUPatterns
);

std::unordered_map<unsigned int, std::shared_ptr<Pattern>> processIExtensions(
    std::shared_ptr<Pattern> pattern,
    const std::unordered_map<unsigned int, std::shared_ptr<Pattern>> &I,
    const std::unordered_map<unsigned int, std::shared_ptr<Sequence>> &sequences,
    float MIN_SUPP,
    float MIN_UTILITY,
    bool &do_s_ext
);

std::unordered_map<unsigned int, std::shared_ptr<Pattern>> processSExtensions(
    std::shared_ptr<Pattern> pattern,
    const std::unordered_map<unsigned int, std::shared_ptr<Pattern>> &S,
    const std::unordered_map<unsigned int, std::shared_ptr<Sequence>> &sequences,
    float MIN_SUPP,
    float MIN_UTILITY
);

PatternClosureResult checkPatternClosure(
    std::shared_ptr<Pattern> pattern,
    std::unordered_map<unsigned int, FCloSublist> &FCHUPatterns
) {
    PatternClosureResult result = {true, false, true};
    
    if (!(FCHUPatterns[pattern->siduls.size()].pattern_max_size < pattern->size)) {
        auto it = FCHUPatterns[pattern->siduls.size()].cloPatterns.begin();
        while (result.isClosed && (it != FCHUPatterns[pattern->siduls.size()].cloPatterns.end())) {
            // Check patterns with size >= current pattern size
            if (((*it)->size >= pattern->size) && ((*it)->name.length() >= pattern->name.length())) {
                if (isContainedBy((*it)->name, pattern->name)) {
                    result.isClosed = false;
                    if ((*it)->SE == pattern->SE) {
                        result.do_s_ext = false;
                        if ((*it)->SLIP == pattern->SLIP) result.isPruned = true;
                    }
                } else {
                    ++it;
                }
            } 
            // Check patterns with size < current pattern size
            else {
                if (isContainedBy(pattern->name, (*it)->name)) {
                    it = FCHUPatterns[pattern->siduls.size()].cloPatterns.erase(it);
                } else {
                    ++it;
                }
            }
        }
        if (result.isClosed) {
            FCHUPatterns[pattern->siduls.size()].cloPatterns.push_back(pattern);
            FCHUPatterns[pattern->siduls.size()].pattern_max_size = std::max(
                FCHUPatterns[pattern->siduls.size()].pattern_max_size,
                pattern->size
            );
        }
    } else {
        // Remove existing patterns that are contained by the new pattern
        FCHUPatterns[pattern->siduls.size()].cloPatterns.erase(
            std::remove_if(
                FCHUPatterns[pattern->siduls.size()].cloPatterns.begin(),
                FCHUPatterns[pattern->siduls.size()].cloPatterns.end(),
                [&](const std::shared_ptr<Pattern> it) {
                    return it->siduls.size() == pattern->siduls.size() &&
                           isContainedBy(pattern->name, it->name);
                }
            ),
            FCHUPatterns[pattern->siduls.size()].cloPatterns.end()
        );
        
        FCHUPatterns[pattern->siduls.size()].cloPatterns.push_back(pattern);
        FCHUPatterns[pattern->siduls.size()].pattern_max_size = pattern->size;
    }
    
    return result;
}

std::unordered_map<unsigned int, std::shared_ptr<Pattern>> processIExtensions(
    std::shared_ptr<Pattern> pattern,
    const std::unordered_map<unsigned int, std::shared_ptr<Pattern>> &I,
    const std::unordered_map<unsigned int, std::shared_ptr<Sequence>> &sequences,
    float MIN_SUPP,
    float MIN_UTILITY,
    bool &do_s_ext
) {
    std::unordered_map<unsigned int, std::shared_ptr<Pattern>> newIList;
    
    for (auto item : I) {
        if (item.first > pattern->lastItem) {
            float extensionLRU = 0;
            unsigned int extensionSupp = 0;
            std::unordered_set<int> commonSeqs;
            
            for (auto seq : item.second->siduls) commonSeqs.insert(seq.first);
            for (auto seq : pattern->siduls) {
                if (commonSeqs.find(seq.first) != commonSeqs.end()) {
                    std::unordered_set<int> commonPoss;
                    for (auto instance : item.second->siduls[seq.first]) 
                        commonPoss.insert(instance->position);
                    for (auto instance : pattern->siduls[seq.first]) {
                        if (commonPoss.find(instance->position) != commonPoss.end()) {
                            extensionLRU += (pattern->siduls[seq.first][0]->utility + pattern->siduls[seq.first][0]->rem);
                            ++extensionSupp;
                            break;
                        }
                    }
                }
            }
            
            if (extensionLRU >= MIN_UTILITY && extensionSupp >= MIN_SUPP) {
                std::shared_ptr<Pattern> extendedPattern = construct_i_ext(pattern, item.second, sequences);
                newIList[item.first] = extendedPattern;
                if (extendedPattern->SE == pattern->SE) do_s_ext = false;                
            }
        }
    }
    
    return newIList;
}

std::unordered_map<unsigned int, std::shared_ptr<Pattern>> processSExtensions(
    std::shared_ptr<Pattern> pattern,
    const std::unordered_map<unsigned int, std::shared_ptr<Pattern>> &S,
    const std::unordered_map<unsigned int, std::shared_ptr<Sequence>> &sequences,
    float MIN_SUPP,
    float MIN_UTILITY
) {
    std::unordered_map<unsigned int, std::shared_ptr<Pattern>> newS;
    
    for (auto item : S) {
        float extensionLRU = 0;
        unsigned int extensionSupp = 0;
        std::unordered_set<int> commonSeqs;
        
        for (auto seq : item.second->siduls) commonSeqs.insert(seq.first);
        for (auto seq : pattern->siduls) {
            if (commonSeqs.find(seq.first) != commonSeqs.end()) {
                if (item.second->siduls[seq.first].back()->position > pattern->siduls[seq.first].front()->position) {
                    extensionLRU += (pattern->siduls[seq.first][0]->utility + pattern->siduls[seq.first][0]->rem);
                    extensionSupp += 1;
                }
            }
        }
        
        if (extensionLRU >= MIN_UTILITY && extensionSupp >= MIN_SUPP) {
            newS[item.first] = item.second;
        }
    }
    
    return newS;
}

void dfs(
    std::shared_ptr<Pattern> pattern,
    std::unordered_map<unsigned int, std::shared_ptr<Pattern>> I,
    std::unordered_map<unsigned int, std::shared_ptr<Pattern>> S,
    float MIN_SUPP,
    float MIN_UTILITY,
    std::unordered_map<unsigned int, std::shared_ptr<Sequence>> sequences,
    std::unordered_map<unsigned int, FCloSublist> &FCHUPatterns,
    float &syncTime
) {
    bool do_s_ext = true;
    if (pattern->umin >= MIN_UTILITY) {
        bool isPruned = false;
        double itime, ftime;
        
        #pragma omp critical
        {
            itime = omp_get_wtime();
            PatternClosureResult closure_result = checkPatternClosure(pattern, FCHUPatterns);
            do_s_ext = closure_result.do_s_ext;
            isPruned = closure_result.isPruned;
            ftime = omp_get_wtime();
            syncTime += (ftime - itime);
        }

        if (isPruned) return;
    }
    if (pattern->RBU < MIN_UTILITY) return;
    
    // Process I-extensions
    std::unordered_map<unsigned int, std::shared_ptr<Pattern>> newIList = 
        processIExtensions(pattern, I, sequences, MIN_SUPP, MIN_UTILITY, do_s_ext);
    
    std::unordered_map<unsigned int, std::shared_ptr<Pattern>> newI, newS;
    for (const auto& item : newIList) {
        newI[item.first] = I.at(item.first);
    }
    
    // Process S-extensions  
    if (do_s_ext) {
        newS = processSExtensions(pattern, S, sequences, MIN_SUPP, MIN_UTILITY);
        
        for (auto item : newS) {
            std::shared_ptr<Pattern> extendedPattern = construct_s_ext(pattern, item.second, sequences);
            #pragma omp task untied shared(syncTime, newS, sequences, FCHUPatterns) firstprivate(extendedPattern)
            {
                dfs(extendedPattern, newS, newS, MIN_SUPP, MIN_UTILITY, sequences, FCHUPatterns, syncTime);
            }
        }
    } else {
        newS = S;
    }
    
    for (auto extendedPattern : newIList) 
        #pragma omp task untied shared(syncTime, newI, newS, sequences, FCHUPatterns) firstprivate(extendedPattern)
        {
            dfs(extendedPattern.second, newI, newS, MIN_SUPP, MIN_UTILITY, sequences, FCHUPatterns, syncTime);
        }
    #pragma omp taskwait
}

int main(int argvc, char** argv) {
    const float MIN_SUPP = std::stof(argv[1]);
    const float MIN_UTILITY = std::stof(argv[2]);
    const std::string INPUT_DATA_PATH = argv[3];

    std::unordered_map<unsigned int, std::shared_ptr<Sequence>> sequences = readInputData(INPUT_DATA_PATH);
    /*
        Scan the database to compute all SIDULs for all items
    */
    std::unordered_map<unsigned int, std::shared_ptr<Pattern>> sidulItems = construct_siduls(sequences);
    /*
        Remove items whose supp < MIN_SUPP || LRU < MIN_UTILITY
    */
    std::unordered_map<unsigned int, std::shared_ptr<Sequence>> updatedSequences = WPS_by_LRU_and_Support(sequences, sidulItems, MIN_SUPP, MIN_UTILITY);
    /*
        Re-construct the siduls with the recently updated sequences
    */
    sidulItems = construct_siduls(updatedSequences);

    std::unordered_map<unsigned int, FCloSublist> FCHUPatterns;

    std::cout << "# items: " << sidulItems.size() << ", # sequences: " << updatedSequences.size() << std::endl;

    float synTime = 0;

    // omp_set_num_threads(2);

    #pragma omp parallel default(none) shared(synTime, sidulItems, FCHUPatterns, updatedSequences, MIN_SUPP, MIN_UTILITY)
    {
        #pragma omp single
        {
            for (auto pattern : sidulItems)
                #pragma omp task untied default(none) shared(synTime, FCHUPatterns, sidulItems, updatedSequences, MIN_SUPP, MIN_UTILITY) firstprivate(pattern)
                {
                    dfs(pattern.second, sidulItems, sidulItems, MIN_SUPP, MIN_UTILITY, updatedSequences, FCHUPatterns, synTime);
                }
            #pragma omp taskwait
        }
    }

    int numOfPattern = 0;
    for (auto it : FCHUPatterns) {
        numOfPattern += it.second.cloPatterns.size();
        for (auto ii : it.second.cloPatterns)
            std::cout << ii->name << 
            ", supp=" << ii->siduls.size() << 
            ", utility=" << ii->umin <<
            std::endl;
    }
    std::cout << "Total: " << numOfPattern << std::endl;

    // std::cout << "SynTime: " << synTime << std::endl;
    
    return 0;
}
