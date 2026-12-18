#pragma once
#include <string>
#include <unordered_set>
#include <vector>
#include "board.h"
#include "solver.h"

std::vector<std::string> loadWordList(const std::string& path);

// Baseline 1: no pruning. Explores every path up to maxLen cells and checks
// each spelled string in a hash set.
SolveResult solveUnpruned(const Board& board,
                          const std::unordered_set<std::string>& words,
                          int minLen = 3, int maxLen = 8);

// Baseline 2: for every dictionary word, search the board for it separately.
SolveResult solvePerWord(const Board& board,
                         const std::vector<std::string>& words, int minLen = 3);