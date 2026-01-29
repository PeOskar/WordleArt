#include "wordle_utils.h"

#include <fstream>

WordleUtils::~WordleUtils() {}

std::unordered_set<std::string> WordleUtils::LoadDictionary(const std::string& filename) {
    std::unordered_set<std::string> dictionary;
    std::ifstream dictionary_file(filename);
    if (!dictionary_file.is_open()) {
        throw DictionaryOpenException(filename);
    }
    std::string line;
    while (std::getline(dictionary_file, line)) {
        dictionary.insert(line);
    }
    return dictionary;
}