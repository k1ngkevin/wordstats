#pragma once
#include <string>
#include <unordered_map>

using frequencyTable = std::unordered_map<std::string, int>;
void analyzeLine(const std::string &s, frequencyTable &table);