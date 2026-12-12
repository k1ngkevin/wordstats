#pragma once
#include <cstdint>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using LocalFrequencyTable = std::unordered_map<std::string, size_t>;
using GlobalFrequencyTable = std::unordered_map<std::string, std::uint64_t>;

using WordFrequency = std::pair<std::uint64_t, std::string>;
using WordFrequencyHeap =
    std::priority_queue<WordFrequency, std::vector<WordFrequency>,
                        std::greater<WordFrequency>>;

void analyzeLine(const std::string &s, LocalFrequencyTable &table);
GlobalFrequencyTable initGlobalFrequencyTable(const std::string &filename);
WordFrequencyHeap nRarestWords(size_t n, const LocalFrequencyTable &localTable,
                               const GlobalFrequencyTable &globalTable);