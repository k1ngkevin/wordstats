#include "str_utils.h"
#include <sstream>
#include <string>

int countWordsInString(const std::string &s) {
    std::stringstream ss(s);
    std::string word;
    int word_count{0};

    while (ss >> word) {
        word_count++;
    }

    return word_count;
}