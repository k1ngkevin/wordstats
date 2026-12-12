#include "str_utils.hpp"
#include <sstream>
#include <string>
#include <string_view>

int countWords(const std::string &s) {
    std::stringstream ss(s);
    std::string word;
    int word_count{0};

    while (ss >> word) {
        word_count++;
    }

    return word_count;
}

// exclude the "." from extension
bool checkExtension(std::string_view s, std::string_view extension) {
    return s.substr(s.find_last_of('.') + 1) == extension;
}