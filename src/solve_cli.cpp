#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <iostream>
#include "board.h"
#include "dictionary.h"
#include "solver.h"
#include "trie.h"

int main(int argc, char** argv) {
    if (argc < 4) {
        std::cerr << "usage: solve_cli ROWS COLS LETTERS [dictionary]\n";
        return 1;
    }
    int rows = std::atoi(argv[1]);
    int cols = std::atoi(argv[2]);
    std::string letters = argv[3];
    std::string dictPath = argc > 4 ? argv[4] : "data/words.txt";

    try {
        Board board(rows, cols, letters);
        Trie trie;
        if (loadDictionary(dictPath, trie) == 0) {
            std::cerr << "could not load dictionary: " << dictPath << "\n";
            return 1;
        }
        auto t0 = std::chrono::steady_clock::now();
        SolveResult res = solveWithTrie(board, trie);
        auto t1 = std::chrono::steady_clock::now();
        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

        for (const auto& w : res.words) std::cout << w << "\n";
        std::printf("\n%zu words, %lld paths explored, %.3f ms\n",
                    res.words.size(), res.nodes_explored, ms);
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}