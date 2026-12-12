#include <analyzer.hpp>
#include <sstream>
#include <string>

void analyzeLine(const std::string &s, frequencyTable &table) {
    std::stringstream ss(s);
    std::string word;

    while (ss >> word) {
        table[word]++;
    }
}