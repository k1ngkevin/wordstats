#include "analyzer.hpp"
#include "str_utils.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cout << "Usage: wordstats <FILE>\n";
        return 1;
    }

    std::string_view arg{argv[1]};
    if (arg == "-h" || arg == "--help") {
        std::cout << "Usage: wordstats <FILE>\n";
        return 1;
    }

    if (argc > 2) {
        std::cout << "Use at most one file\n";
        return 1;
    }

    if (!checkExtension(arg, "txt")) {
        std::cout << "wordstats only accepts .txt files\n";
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cout << "error opening file\n";
        return 1;
    }

    std::string s;
    int wordCount{0};
    frequencyTable table;

    while (std::getline(file, s)) {
        wordCount += countWords(s);
        analyzeLine(s, table);
    }

    file.close();
    std::cout << "word count: " << wordCount << '\n';
    std::cout << "unique words: " << table.size() << '\n';
    return 0;
}