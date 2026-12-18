#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include "board.h"
#include "solver.h"
#include "trie.h"

static int failures = 0;
#define CHECK(cond)                                                    \
    do {                                                               \
        if (!(cond)) {                                                 \
            std::printf("FAIL line %d: %s\n", __LINE__, #cond);        \
            ++failures;                                                \
        }                                                              \
    } while (0)

static Trie makeTrie(const std::vector<std::string>& words) {
    Trie t;
    for (const auto& w : words) t.insert(w);
    return t;
}

// Every path must spell its word using adjacent cells, with no cell reused.
static bool pathsAreValid(const Board& b, const SolveResult& r) {
    if (r.words.size() != r.paths.size()) return false;
    int cols = b.cols();
    for (std::size_t i = 0; i < r.words.size(); ++i) {
        const std::string& w = r.words[i];
        const std::vector<int>& p = r.paths[i];
        if (p.size() != w.size()) return false;
        for (std::size_t j = 0; j < p.size(); ++j) {
            int cell = p[j];
            if (cell < 0 || cell >= b.rows() * cols) return false;
            if (b.at(cell / cols, cell % cols) != w[j]) return false;
            for (std::size_t k = 0; k < j; ++k)
                if (p[k] == cell) return false;
            if (j > 0) {
                int pr = p[j - 1] / cols, pc = p[j - 1] % cols;
                int cr = cell / cols, cc = cell % cols;
                if (std::abs(pr - cr) > 1 || std::abs(pc - cc) > 1) return false;
            }
        }
    }
    return true;
}

int main() {
    // 1) 2x2 board: all four cells touch each other, so any permutation of
    //    c,a,r,t is a legal path. "tact"/"tat" need two t's, "cats" needs an s.
    {
        Board b(2, 2, "cart");
        Trie t = makeTrie({"cat", "car", "cart", "art", "rat", "tar", "arc",
                           "act", "tact", "tat", "cats", "dog"});
        SolveResult r = solveWithTrie(b, t);
        std::vector<std::string> expected = {"act", "arc", "art", "car",
                                             "cart", "cat", "rat", "tar"};
        CHECK(r.words == expected);
        CHECK(pathsAreValid(b, r));
        CHECK(r.nodes_explored > 0);
    }

    // 2) Adjacency matters: on "c a t" in one row, c and t are NOT adjacent,
    //    so "act" is impossible but "cat" works with path 0,1,2.
    {
        Board b(3, 3, "catxxxxxx");
        Trie t = makeTrie({"cat", "act"});
        SolveResult r = solveWithTrie(b, t);
        CHECK(r.words == std::vector<std::string>({"cat"}));
        CHECK(r.paths.size() == 1);
        CHECK(r.paths[0] == std::vector<int>({0, 1, 2}));
        CHECK(pathsAreValid(b, r));
    }

    // 3) Minimum word length, and uppercase input is lowercased.
    {
        Board b(2, 2, "CART");
        Trie t = makeTrie({"at", "cat"});
        CHECK(solveWithTrie(b, t).words == std::vector<std::string>({"cat"}));
        CHECK(solveWithTrie(b, t, 2).words ==
              std::vector<std::string>({"at", "cat"}));
    }

    // 4) Empty result when nothing matches.
    {
        Board b(2, 2, "zzzz");
        Trie t = makeTrie({"cat"});
        SolveResult r = solveWithTrie(b, t);
        CHECK(r.words.empty());
        CHECK(r.nodes_explored == 0);
    }

    // 5) Bad boards are rejected.
    {
        bool threw = false;
        try { Board b(2, 2, "abc"); } catch (const std::invalid_argument&) { threw = true; }
        CHECK(threw);
        threw = false;
        try { Board b(2, 2, "ab1d"); } catch (const std::invalid_argument&) { threw = true; }
        CHECK(threw);
    }

    if (failures == 0) std::printf("All solver tests passed\n");
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}