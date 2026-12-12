#include "str_utils.h"
#include <fstream>
#include <iostream>
#include <string>
// total words, unique words, characters, average word length
// most frequent words, rarest words
// average rarity
// lexical diversity = unique words / total words

int main(int argc, char *argv[]) {
    std::ifstream file("example.txt");
    if (!file.is_open()) {
        std::cout << "error opening file\n";
        return 1;
    }

    std::string s;
    int wordCount{0};

    while (std::getline(file, s)) {
        wordCount += countWordsInString(s);
    }

    file.close();
    std::cout << "word count: " << wordCount << '\n';
    return 0;
}