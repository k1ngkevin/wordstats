#include <analyzer.hpp>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

void analyzeLine(const std::string &s, LocalFrequencyTable &table) {
    std::stringstream ss(s);
    std::string word;

    while (ss >> word) {
        table[word]++;
    }
}

GlobalFrequencyTable initGlobalFrequencyTable(const std::string &filename) {
    GlobalFrequencyTable table;
    std::string s;
    int rank{1};

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "failed to init global table\n";
        return table;
    }

    while (std::getline(file, s)) {
        std::stringstream ss(s);
        std::string firstWord;
        if (ss >> firstWord) {
            table[firstWord] = rank++;
        }
    }
    file.close();
    return table;
}

WordFrequencyHeap nRarestWords(size_t n, const LocalFrequencyTable &localTable,
                               const GlobalFrequencyTable &globalTable) {

    WordFrequencyHeap rarestWords;

    if (n <= 0) {
        return rarestWords;
    }

    for (const auto &[word, frequency] : localTable) {
        auto it = globalTable.find(word);

        if (it == globalTable.end()) {
            continue;
        }

        auto globalFrequency = it->second;

        if (rarestWords.size() < n) {
            rarestWords.push({globalFrequency, word});
        } else if (globalFrequency > rarestWords.top().first) {
            rarestWords.pop();
            rarestWords.push({globalFrequency, word});
        }
    }

    return rarestWords;
}
