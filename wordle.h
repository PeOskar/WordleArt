#ifndef WORDLE_H
#define WORDLE_H

#include <string>
#include <unordered_set>

class Wordle {
    public:
        Wordle();
        Wordle(std::unordered_set<std::string>);
        std::unordered_set<std::string> GetDictionary() const;
        void SetDictionary(const std::unordered_set<std::string>);
        std::string FindPattern(const std::string&, const std::string&) const;
    private:
        std::unordered_set<std::string> dictionary_;
};

#endif