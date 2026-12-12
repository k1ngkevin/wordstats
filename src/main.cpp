#include "analyzer.hpp"
#include "str_utils.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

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
    LocalFrequencyTable localTable;

    while (std::getline(file, s)) {
        wordCount += countWords(s);
        analyzeLine(s, localTable);
    }

    GlobalFrequencyTable globalTable =
        initGlobalFrequencyTable("data/count_1w.txt");

    size_t n{5};
    WordFrequencyHeap rarestWords = nRarestWords(n, localTable, globalTable);

    file.close();
    std::cout << "word count: " << wordCount << '\n';
    std::cout << "unique words: " << localTable.size() << '\n';
    std::cout << "top " << n << " rarest words: \n";

    int count{0};

    std::vector<WordFrequency> words;
    while (!rarestWords.empty()) {
        words.push_back(rarestWords.top());
        rarestWords.pop();
    }

    for (auto it = words.rbegin(); it != words.rend(); it++) {
        std::cout << ++count << ". " << it->second << '\n';
    }

    return 0;
}