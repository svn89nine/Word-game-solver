#include <algorithm>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <functional>
#include <iomanip>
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

using Clock = std::chrono::steady_clock;
static const int kBoards = 6;  // random boards averaged per data point

static std::string randomLetters(std::mt19937& rng, int n) {
    static const std::string pool = "eeeeeaaaaiiiooonnnrrrtttsssllcduumpphbgyfwkv";
    std::string s;
    for (int i = 0; i < n; ++i) s.push_back(pool[rng() % pool.size()]);
    return s;
}

struct Avg { double ms = 0, explored = 0, words = 0; };

static Avg measure(const std::vector<Board>& boards,
                   const std::function<SolveResult(const Board&)>& fn) {
    Avg a;
    for (const Board& b : boards) {
        auto t0 = Clock::now();
        SolveResult r = fn(b);
        auto t1 = Clock::now();
        a.ms += std::chrono::duration<double, std::milli>(t1 - t0).count();
        a.explored += static_cast<double>(r.nodes_explored);
        a.words += static_cast<double>(r.words.size());
    }
    double n = static_cast<double>(boards.size());
    a.ms /= n; a.explored /= n; a.words /= n;
    return a;
}

struct Dicts {
    Trie trie;
    RadixTree radix;
    std::unordered_set<std::string> set;
    std::vector<std::string> list;
};

static void build(Dicts& d, const std::vector<std::string>& words) {
    d.list = words;
    for (const auto& w : words) {
        d.trie.insert(w);
        d.radix.insert(w);
        d.set.insert(w);
    }
}

static void runAll(std::ofstream& out, const std::string& xval, const Dicts& d,
                   const std::vector<Board>& boards, int n) {
    struct Entry {
        const char* name;
        std::function<SolveResult(const Board&)> fn;
        bool enabled;
    };
    std::vector<Entry> algos = {
        {"trie", [&](const Board& b) { return solveWithTrie(b, d.trie); }, true},
        {"radix", [&](const Board& b) { return solveGeneric(b, d.radix); }, true},
        {"per_word", [&](const Board& b) { return solvePerWord(b, d.list); }, true},
        {"unpruned", [&](const Board& b) { return solveUnpruned(b, d.set, 3, n * n); }, n <= 4},
    };
    for (auto& a : algos) {
        if (!a.enabled) continue;
        Avg r = measure(boards, a.fn);
        out << xval << ',' << a.name << ',' << r.ms << ',' << r.explored << ',' << r.words << '\n';
        std::printf("  %-9s %10.3f ms  %14.0f paths  %7.1f words\n", a.name, r.ms,
                    r.explored, r.words);
    }
}

int main(int argc, char** argv) {
    std::string dict = argc > 1 ? argv[1] : "data/words.txt";
    std::string outdir = argc > 2 ? argv[2] : "bench";
    std::vector<std::string> words = loadWordList(dict);
    if (words.empty()) { std::fprintf(stderr, "cannot read %s\n", dict.c_str()); return 1; }
    std::mt19937 rng(2026);

    // Experiment 1: runtime and paths explored vs board size (full dictionary).
    {
        std::printf("Experiment 1: board size\n");
        Dicts full;
        build(full, words);
        std::ofstream f(outdir + "/results_boardsize.csv");
        f << std::fixed << std::setprecision(4);
        f << "board_size,algorithm,avg_ms,avg_paths_explored,avg_words_found\n";
        for (int n : {3, 4, 5, 6}) {
            std::vector<Board> boards;
            for (int i = 0; i < kBoards; ++i) boards.emplace_back(n, n, randomLetters(rng, n * n));
            std::printf("board %dx%d\n", n, n);
            runAll(f, std::to_string(n), full, boards, n);
        }
    }

    // Experiment 2: runtime vs dictionary size on 4x4 boards, plus memory.
    {
        std::printf("Experiment 2: dictionary size (4x4 boards)\n");
        std::vector<Board> boards;
        for (int i = 0; i < kBoards; ++i) boards.emplace_back(4, 4, randomLetters(rng, 16));
        std::vector<std::string> shuffled = words;
        std::shuffle(shuffled.begin(), shuffled.end(), rng);

        std::ofstream f(outdir + "/results_dictsize.csv");
        f << std::fixed << std::setprecision(4);
        f << "dict_words,algorithm,avg_ms,avg_paths_explored,avg_words_found\n";
        std::ofstream m(outdir + "/results_memory.csv");
        m << "dict_words,trie_nodes,radix_nodes,trie_bytes,radix_bytes\n";

        for (double frac : {0.1, 0.25, 0.5, 0.75, 1.0}) {
            std::size_t k = static_cast<std::size_t>(shuffled.size() * frac);
            std::vector<std::string> sub(shuffled.begin(), shuffled.begin() + k);
            Dicts d;
            build(d, sub);
            std::printf("dictionary of %zu words\n", k);
            runAll(f, std::to_string(k), d, boards, 4);
            m << k << ',' << d.trie.nodeCount() << ',' << d.radix.nodeCount() << ','
              << d.trie.memoryBytes() << ',' << d.radix.memoryBytes() << '\n';
            std::printf("  trie: %zu nodes, %.1f MB | radix: %zu nodes, %.1f MB\n",
                        d.trie.nodeCount(), d.trie.memoryBytes() / 1048576.0,
                        d.radix.nodeCount(), d.radix.memoryBytes() / 1048576.0);
        }
    }
    std::printf("done. CSVs written to %s/\n", outdir.c_str());
    return 0;
}