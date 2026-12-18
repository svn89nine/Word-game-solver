#pragma once
#include <functional>
#include <map>
#include <string>
#include <vector>
#include "board.h"
#include "solver.h"

// Pruned DFS using only prefix/contains queries. Works with Trie or RadixTree.
template <class Dict>
SolveResult solveGeneric(const Board& board, const Dict& dict, int minLen = 3) {
    const int R = board.rows(), C = board.cols();
    std::vector<bool> visited(R * C, false);
    std::string cur;
    std::vector<int> path;
    std::map<std::string, std::vector<int>> found;
    long long explored = 0;

    std::function<void(int, int)> dfs = [&](int r, int c) {
        cur.push_back(board.at(r, c));
        if (dict.hasPrefix(cur)) {  // the pruning step
            ++explored;
            int idx = r * C + c;
            visited[idx] = true;
            path.push_back(idx);
            if (static_cast<int>(cur.size()) >= minLen && dict.contains(cur))
                found.emplace(cur, path);
            for (int dr = -1; dr <= 1; ++dr)
                for (int dc = -1; dc <= 1; ++dc) {
                    if (dr == 0 && dc == 0) continue;
                    int nr = r + dr, nc = c + dc;
                    if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                    if (visited[nr * C + nc]) continue;
                    dfs(nr, nc);
                }
            path.pop_back();
            visited[idx] = false;
        }
        cur.pop_back();
    };

    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c) dfs(r, c);

    SolveResult res;
    for (const auto& kv : found) {
        res.words.push_back(kv.first);
        res.paths.push_back(kv.second);
    }
    res.nodes_explored = explored;
    return res;
}