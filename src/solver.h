#pragma once
#include <string>
#include <vector>
#include "board.h"
#include "trie.h"

struct SolveResult {
    std::vector<std::string> words;        // unique, sorted alphabetically
    std::vector<std::vector<int>> paths;   // paths[i] = cell indices spelling words[i]
    long long nodes_explored = 0;          // how many path extensions were made
};

// Trie-pruned DFS: abandons a path as soon as it is not a prefix of any word.
SolveResult solveWithTrie(const Board& board, const Trie& trie, int minLen = 3);