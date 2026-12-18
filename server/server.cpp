#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

#include "httplib.h"
#include "baselines.h"
#include "board.h"
#include "radix.h"
#include "solver.h"
#include "solver_generic.h"
#include "trie.h"

namespace {

struct App {
    std::vector<std::string> words;
    std::unordered_set<std::string> wordSet;
    Trie trie;
    RadixTree radix;
};

struct Timed {
    SolveResult r;
    double ms = 0;
    bool skipped = false;
};

Timed runAlgo(const App& app, const std::string& algo, const Board& b) {
    Timed t;
    int cells = b.rows() * b.cols();
    if (algo == "unpruned" && cells > 16) { t.skipped = true; return t; }
    auto t0 = std::chrono::steady_clock::now();
    if (algo == "trie") t.r = solveWithTrie(b, app.trie);
    else if (algo == "radix") t.r = solveGeneric(b, app.radix);
    else if (algo == "perword") t.r = solvePerWord(b, app.words);
    else if (algo == "unpruned") t.r = solveUnpruned(b, app.wordSet, 3, cells);
    else throw std::invalid_argument("unknown algorithm");
    auto t1 = std::chrono::steady_clock::now();
    t.ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    return t;
}

Board parseBoard(const httplib::Request& req) {
    if (!req.has_param("size") || !req.has_param("letters"))
        throw std::invalid_argument("missing size or letters");
    int n = std::atoi(req.get_param_value("size").c_str());
    if (n < 2 || n > 8) throw std::invalid_argument("size must be between 2 and 8");
    return Board(n, n, req.get_param_value("letters"));
}

void fail(httplib::Response& res, const std::string& msg) {
    res.status = 400;
    res.set_content("{\"error\":\"" + msg + "\"}", "application/json");
}

}  // namespace

int main(int argc, char** argv) {
    std::string dict = argc > 1 ? argv[1] : "data/words.txt";
    std::string webdir = argc > 2 ? argv[2] : "web";
    int port = argc > 3 ? std::atoi(argv[3]) : 8080;

    App app;
    app.words = loadWordList(dict);
    if (app.words.empty()) {
        std::fprintf(stderr, "could not load dictionary: %s (run from the repo root)\n",
                     dict.c_str());
        return 1;
    }
    for (const auto& w : app.words) {
        app.trie.insert(w);
        app.radix.insert(w);
        app.wordSet.insert(w);
    }
    std::printf("loaded %zu words\n", app.words.size());

    httplib::Server svr;
    if (!svr.set_mount_point("/", webdir)) {
        std::fprintf(stderr, "could not serve folder: %s\n", webdir.c_str());
        return 1;
    }

    svr.Get("/solve", [&app](const httplib::Request& req, httplib::Response& res) {
        try {
            Board b = parseBoard(req);
            std::string algo = req.has_param("algo") ? req.get_param_value("algo") : "trie";
            Timed t = runAlgo(app, algo, b);
            if (t.skipped)
                throw std::invalid_argument("unpruned search is disabled above 4x4 (too slow)");
            std::ostringstream o;
            o << std::fixed << std::setprecision(3);
            o << "{\"algo\":\"" << algo << "\",\"ms\":" << t.ms
              << ",\"explored\":" << t.r.nodes_explored
              << ",\"count\":" << t.r.words.size() << ",\"words\":[";
            for (std::size_t i = 0; i < t.r.words.size(); ++i) {
                if (i) o << ",";
                o << "{\"w\":\"" << t.r.words[i] << "\",\"p\":[";
                const auto& p = t.r.paths[i];
                for (std::size_t j = 0; j < p.size(); ++j) o << (j ? "," : "") << p[j];
                o << "]}";
            }
            o << "]}";
            res.set_content(o.str(), "application/json");
        } catch (const std::exception& e) {
            fail(res, e.what());
        }
    });

    svr.Get("/compare", [&app](const httplib::Request& req, httplib::Response& res) {
        try {
            Board b = parseBoard(req);
            std::ostringstream o;
            o << std::fixed << std::setprecision(3);
            o << "{\"results\":[";
            bool first = true;
            for (const char* algo : {"trie", "radix", "perword", "unpruned"}) {
                Timed t = runAlgo(app, algo, b);
                if (!first) o << ",";
                first = false;
                o << "{\"algo\":\"" << algo << "\",";
                if (t.skipped) {
                    o << "\"skipped\":true}";
                } else {
                    o << "\"skipped\":false,\"ms\":" << t.ms
                      << ",\"explored\":" << t.r.nodes_explored
                      << ",\"count\":" << t.r.words.size() << "}";
                }
            }
            o << "]}";
            res.set_content(o.str(), "application/json");
        } catch (const std::exception& e) {
            fail(res, e.what());
        }
    });

    svr.Get("/info", [&app](const httplib::Request&, httplib::Response& res) {
        std::ostringstream o;
        o << "{\"words\":" << app.trie.wordCount()
          << ",\"trie_nodes\":" << app.trie.nodeCount()
          << ",\"radix_nodes\":" << app.radix.nodeCount()
          << ",\"trie_bytes\":" << app.trie.memoryBytes()
          << ",\"radix_bytes\":" << app.radix.memoryBytes() << "}";
        res.set_content(o.str(), "application/json");
    });

    std::printf("Serving on http://localhost:%d  (Ctrl+C to stop)\n", port);
    svr.listen("0.0.0.0", port);
    return 0;
}