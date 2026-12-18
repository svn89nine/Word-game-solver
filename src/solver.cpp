#include "solver.h"
#include <map>

namespace {

struct Search {
    const Board& board;
    const Trie& trie;
    int minLen;
    std::vector<bool> visited;
    std::string cur;
    std::vector<int> path;
    std::map<std::string, std::vector<int>> found;  // word -> first path found
    long long explored = 0;

    Search(const Board& b, const Trie& t, int m)
        : board(b), trie(t), minLen(m),
          visited(b.rows() * b.cols(), false) {}

    // Precondition: `node` is the trie node reached after consuming (r, c).
    void dfs(int r, int c, int node) {
        ++explored;
        int idx = r * board.cols() + c;
        visited[idx] = true;
        cur.push_back(board.at(r, c));
        path.push_back(idx);

        if (static_cast<int>(cur.size()) >= minLen && trie.isWord(node))
            found.emplace(cur, path);  // emplace keeps the first path

        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) continue;
                int nr = r + dr, nc = c + dc;
                if (nr < 0 || nr >= board.rows() || nc < 0 || nc >= board.cols())
                    continue;
                if (visited[nr * board.cols() + nc]) continue;
                int next = trie.child(node, board.at(nr, nc));
                if (next != Trie::NONE)  // the pruning step
                    dfs(nr, nc, next);
            }
        }

        path.pop_back();
        cur.pop_back();
        visited[idx] = false;
    }
};

}  // namespace

SolveResult solveWithTrie(const Board& board, const Trie& trie, int minLen) {
    Search s(board, trie, minLen);
    for (int r = 0; r < board.rows(); ++r) {
        for (int c = 0; c < board.cols(); ++c) {
            int node = trie.child(trie.root(), board.at(r, c));
            if (node != Trie::NONE) s.dfs(r, c, node);
        }
    }
    SolveResult res;
    for (const auto& kv : s.found) {
        res.words.push_back(kv.first);
        res.paths.push_back(kv.second);
    }
    res.nodes_explored = s.explored;
    return res;
}