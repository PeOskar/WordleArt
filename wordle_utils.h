#ifndef WORDLE_UTILS_H
#define WORDLE_UTILS_H

#include "wordle_exceptions.h"

#include <string>
#include <unordered_set>

class Wordle;

class WordleUtils {
    public:
        WordleUtils() = delete;
        ~WordleUtils();

        static std::unordered_set<std::string> LoadDictionary(const std::string&);
};

#endif