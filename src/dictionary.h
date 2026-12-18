#pragma once
#include <cstddef>
#include <string>
#include "trie.h"

// Loads one word per line into the trie. Returns the number of words
// inserted (0 if the file can't be opened).
std::size_t loadDictionary(const std::string& path, Trie& trie);