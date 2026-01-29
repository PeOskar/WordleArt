#include "wordle_exceptions.h"

WordleException::WordleException() : std::exception() {};

DictionaryOpenException::DictionaryOpenException(const std::string& dictionary) : WordleException() {
    dictionary_ = dictionary;
}

const char* DictionaryOpenException::what() const noexcept {
    std::ostringstream oss;
    oss << "No se puede abrir el archivo " << dictionary_;
    m_cached_ = oss.str();
    return m_cached_.c_str();
}