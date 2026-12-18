#include <cstdio>
#include <cstdlib>
#include <random>
#include <string>
#include <unordered_set>
#include <vector>
#include "baselines.h"
#include "board.h"
#include "radix.h"
#include "solver.h"
#include "solver_generic.h"
#include "trie.h"

#ifndef DICT_PATH
#define DICT_PATH "data/words.txt"
#endif

static int failures = 0;
#define CHECK(cond)                                                    \
    do {                                                               \
        if (!(cond)) {                                                 \
            std::printf("FAIL line %d: %s\n", __LINE__, #cond);        \
            ++failures;                                                \
        }                                                              \
    } while (0)

static std::string randomLetters(std::mt19937& rng, int n) {
    static const std::string pool = "eeeeeaaaaiiiooonnnrrrtttsssllcduumpphbgyfwkv";
    std::string s;
    for (int i = 0; i < n; ++i) s.push_back(pool[rng() % pool.size()]);
    return s;
}

int main() {
    std::vector<std::string> words = loadWordList(DICT_PATH);
    if (words.size() < 1000) {
        std::printf("dictionary not found or too small: %s\n", DICT_PATH);
        return EXIT_FAILURE;
    }
    Trie trie;
    RadixTree radix;
    std::unordered_set<std::string> wordSet(words.begin(), words.end());
    for (const auto& w : words) {
        trie.insert(w);
        radix.insert(w);
    }
    CHECK(trie.wordCount() == radix.wordCount());
    CHECK(trie.wordCount() == wordSet.size());
    std::printf("words: %zu, trie nodes: %zu, radix nodes: %zu\n",
                trie.wordCount(), trie.nodeCount(), radix.nodeCount());

    bool allFound = true;
    for (const auto& w : words) allFound = allFound && trie.contains(w) && radix.contains(w);
    CHECK(allFound);

    std::mt19937 rng(12345);

    // Trie and radix tree must answer prefix/contains queries identically.
    bool agree = true;
    for (int i = 0; i < 20000; ++i) {
        std::string w = words[rng() % words.size()];
        std::string p = w.substr(0, 1 + rng() % w.size());
        if (rng() % 2) p.back() = static_cast<char>('a' + rng() % 26);
        agree = agree && trie.hasPrefix(p) == radix.hasPrefix(p);
        agree = agree && trie.contains(p) == radix.contains(p);
        agree = agree && radix.contains(p) == (wordSet.count(p) > 0);
    }
    CHECK(agree);

    // All solvers must find exactly the same words on random boards.
    struct Case { int n; int count; };
    for (Case cs : {Case{3, 25}, Case{4, 2}}) {
        for (int k = 0; k < cs.count; ++k) {
            Board b(cs.n, cs.n, randomLetters(rng, cs.n * cs.n));
            SolveResult a = solveWithTrie(b, trie);
            SolveResult g = solveGeneric(b, trie);
            SolveResult r = solveGeneric(b, radix);
            SolveResult p = solvePerWord(b, words);
            SolveResult u = solveUnpruned(b, wordSet, 3, cs.n * cs.n);
            CHECK(a.words == g.words);
            CHECK(a.words == r.words);
            CHECK(a.words == p.words);
            CHECK(a.words == u.words);
            CHECK(a.nodes_explored == g.nodes_explored);
            CHECK(g.nodes_explored == r.nodes_explored);
            CHECK(a.nodes_explored <= u.nodes_explored);
            std::printf("%dx%d board %d: %zu words | explored: trie %lld, unpruned %lld\n",
                        cs.n, cs.n, k, a.words.size(), a.nodes_explored,
                        u.nodes_explored);
        }
    }

    if (failures == 0) std::printf("All agreement tests passed\n");
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}