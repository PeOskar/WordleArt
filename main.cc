#include "wordle.h"
#include "wordle_utils.h"
#include "wordle_constants.h"

#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Invalid arguments. Example: ./main dictionary.txt\n";
        return 1;
    }
    std::string dictionary_filename = std::string(argv[1]);
    Wordle wordle;
    try {
        wordle = WordleUtils::LoadDictionary(dictionary_filename);
    } catch (WordleException& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    std::string word;
    std::cout << "Type the current daily wordle word (all lowercase): \n";
    std::cin >> word;
    std::string pattern_to_match;
    for (int i{0}; i < 5; ++i) {
        std::cout << "Type pattern to match: (0: black | 1: yellow | 2: green | 3: non-black)\n";
        std::cin >> pattern_to_match;
        std::string match = wordle.FindPattern(pattern_to_match, word);
        if (!match.empty()) {
            std::cout << "Match found! Word is: " << match << std::endl;
        } else {
            std::cout << "Match not found.\n";
        }
    }
    return 0;
}