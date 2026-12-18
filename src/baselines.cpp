#include "baselines.h"
#include <fstream>
#include <map>

std::vector<std::string> loadWordList(const std::string& path) {
    std::vector<std::string> out;
    std::ifstream in(path);
    std::string w;
    while (std::getline(in, w)) {
        while (!w.empty() && (w.back() == '\r' || w.back() == ' ')) w.pop_back();
        if (!w.empty()) out.push_back(w);
    }
    return out;
}

namespace {

struct Unpruned {
    const Board& b;
    const std::unordered_set<std::string>& words;
    int minLen, maxLen;
    std::vector<bool> visited;
    std::string cur;
    std::vector<int> path;
    std::map<std::string, std::vector<int>> found;
    long long explored = 0;

    Unpruned(const Board& board, const std::unordered_set<std::string>& w,
             int mn, int mx)
        : b(board), words(w), minLen(mn), maxLen(mx),
          visited(board.rows() * board.cols(), false) {}

    void dfs(int r, int c) {
        ++explored;
        int idx = r * b.cols() + c;
        visited[idx] = true;
        cur.push_back(b.at(r, c));
        path.push_back(idx);
        int len = static_cast<int>(cur.size());

        if (len >= minLen && words.count(cur)) found.emplace(cur, path);

        if (len < maxLen) {
            for (int dr = -1; dr <= 1; ++dr)
                for (int dc = -1; dc <= 1; ++dc) {
                    if (dr == 0 && dc == 0) continue;
                    int nr = r + dr, nc = c + dc;
                    if (nr < 0 || nr >= b.rows() || nc < 0 || nc >= b.cols()) continue;
                    if (visited[nr * b.cols() + nc]) continue;
                    dfs(nr, nc);
                }
        }
        path.pop_back();
        cur.pop_back();
        visited[idx] = false;
    }
};

// Tries to spell w[pos..] starting at (r, c). On success the path stays filled.
bool matchFrom(const Board& b, const std::string& w, std::size_t pos, int r, int c,
               std::vector<bool>& visited, std::vector<int>& path,
               long long& explored) {
    if (b.at(r, c) != w[pos]) return false;
    ++explored;
    int idx = r * b.cols() + c;
    visited[idx] = true;
    path.push_back(idx);
    if (pos + 1 == w.size()) return true;
    for (int dr = -1; dr <= 1; ++dr)
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = r + dr, nc = c + dc;
            if (nr < 0 || nr >= b.rows() || nc < 0 || nc >= b.cols()) continue;
            if (visited[nr * b.cols() + nc]) continue;
            if (matchFrom(b, w, pos + 1, nr, nc, visited, path, explored)) return true;
        }
    visited[idx] = false;
    path.pop_back();
    return false;
}

}  // namespace

SolveResult solveUnpruned(const Board& board,
                          const std::unordered_set<std::string>& words,
                          int minLen, int maxLen) {
    Unpruned s(board, words, minLen, maxLen);
    for (int r = 0; r < board.rows(); ++r)
        for (int c = 0; c < board.cols(); ++c) s.dfs(r, c);
    SolveResult res;
    for (const auto& kv : s.found) {
        res.words.push_back(kv.first);
        res.paths.push_back(kv.second);
    }
    res.nodes_explored = s.explored;
    return res;
}

SolveResult solvePerWord(const Board& board,
                         const std::vector<std::string>& words, int minLen) {
    long long explored = 0;
    std::map<std::string, std::vector<int>> found;
    std::vector<bool> visited(board.rows() * board.cols(), false);
    std::vector<int> path;
    const std::size_t maxLen = static_cast<std::size_t>(board.rows() * board.cols());

    for (const auto& w : words) {
        if (static_cast<int>(w.size()) < minLen || w.size() > maxLen) continue;
        bool ok = false;
        for (int r = 0; r < board.rows() && !ok; ++r)
            for (int c = 0; c < board.cols() && !ok; ++c)
                ok = matchFrom(board, w, 0, r, c, visited, path, explored);
        if (ok) {
            found.emplace(w, path);
            for (int i : path) visited[i] = false;
            path.clear();
        }
    }
    SolveResult res;
    for (const auto& kv : found) {
        res.words.push_back(kv.first);
        res.paths.push_back(kv.second);
    }
    res.nodes_explored = explored;
    return res;
}