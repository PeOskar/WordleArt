#ifndef WORDLE_EXCEPTIONS
#define WORDLE_EXCEPTIONS

#include <exception>
#include <string>
#include <sstream>

class WordleException : public std::exception {
    public:
        WordleException();
        virtual const char* what() const noexcept override = 0;
    protected:
        mutable std::string m_cached_;
};

class DictionaryOpenException : public WordleException {
    public:
        DictionaryOpenException(const std::string& dictionary);
        const char* what() const noexcept override;
    private:
        std::string dictionary_;
};

#endif