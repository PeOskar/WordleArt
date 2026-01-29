#include "wordle.h"
#include "wordle_constants.h"

#include <vector>

Wordle::Wordle() {}

Wordle::Wordle(std::unordered_set<std::string> dictionary) {
    dictionary_ = dictionary;
}

std::unordered_set<std::string> Wordle::GetDictionary() const {
    return dictionary_;
}

void Wordle::SetDictionary(const std::unordered_set<std::string> dictionary) {
    dictionary_ = dictionary;
}

std::string Wordle::FindPattern(const std::string& pattern_to_match, const std::string& word) const {
    for (const std::string& candidate : dictionary_) {

        if (candidate.length() != word.length()) continue;

        std::string generated_pattern = candidate;
        std::string temp_solution = word;
        
        // Initialize pattern to all BLACK
        for(size_t i = 0; i < generated_pattern.size(); ++i) { 
            generated_pattern[i] = kBLACK_SQUARE; 
        }

        // --- PASS 1: GREEN (Exact Matches) ---
        for (size_t i = 0; i < candidate.size(); ++i) {
            if (candidate[i] == temp_solution[i]) {
                generated_pattern[i] = kGREEN_SQUARE;
                temp_solution[i] = '#'; // Mark this letter as "used"
            }
        }

        // --- PASS 2: YELLOW (Existence Matches) ---
        for (size_t i = 0; i < candidate.size(); ++i) {
            // Skip if we already marked it Green
            if (generated_pattern[i] == kGREEN_SQUARE) continue;

            size_t found_pos = temp_solution.find(candidate[i]);
            if (found_pos != std::string::npos) {
                generated_pattern[i] = kYELLOW_SQUARE;
                temp_solution[found_pos] = '#'; // Mark this letter as "used"
            } 
        }

        bool match = true;
        for (size_t i = 0; i < 5; ++i) {
            // Case A: User wants specifically BLACK (0), but we generated something else (1 or 2).
            if (pattern_to_match[i] == kBLACK_SQUARE && generated_pattern[i] != kBLACK_SQUARE) {
                match = false;
                break;
            }
            
            // Case B: User wants NONBLACK (3).
            if (pattern_to_match[i] == kNONBLACK_SQUARE) {
                if (generated_pattern[i] == kBLACK_SQUARE) {
                    match = false;
                    break;
                }
            }
            // Case C: User wants specific GREEN (2) or YELLOW (1).
            else if (pattern_to_match[i] != kNONBLACK_SQUARE && pattern_to_match[i] != generated_pattern[i]) {
                match = false;
                break;
            }
        }

        if (match) {
            // Don't return the solution itself
            if (candidate == word) {
                 continue;
            }
            return candidate;
        }
    }

    return "";
}