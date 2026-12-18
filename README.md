# Word Game Solver

A Boggle-style solver: enter or randomize a letter grid, press Solve, and watch each word highlight along its path on the board. The core data structures (a **trie** and a **radix tree**) are written from scratch in C++ and compared against two baseline approaches.

## Build and run

Requires a C++17 compiler and CMake (tested on Linux / GitHub Codespaces). Run everything from the repo root.

```bash
cmake -B build && cmake --build build
ctest --test-dir build --output-on-failure   # correctness tests
./build/server                               # web app on http://localhost:8080
./build/solve_cli 4 4 tcaerlosnpidhmkg       # command-line solver
./build/bench data/words.txt bench           # benchmarks (writes CSVs to bench/)
python3 bench/plot.py bench                  # plots (needs matplotlib)
```

In Codespaces, open the **Ports** tab and click the globe next to port 8080 to open the app. Keep the server's terminal open while using it.

## Example

```
$ ./build/solve_cli 4 4 tcaerlosnpidhmkg
...
261 words, 922 paths explored, 0.311 ms
```

In the web app, click any word to see its path numbered on the grid, press **Play all** to step through every word, or press **Compare all algorithms** to time all four approaches on the current board.

## Approaches compared

1. **Trie-pruned DFS.** Depth-first search from every cell; a path is abandoned as soon as it is not a prefix of any dictionary word.
2. **Radix-tree-pruned DFS.** The same search over a compressed tree (edges hold whole strings).
3. **Baseline: search each word.** For every dictionary word, look for it on the board separately.
4. **Baseline: unpruned DFS.** Explore every path (up to the board size) and check each spelled string in a hash set.

## Results

4x4 board, full dictionary (363,794 words), averaged over random boards:

| Approach | Time | Paths explored |
|---|---|---|
| Trie (pruned) | 0.23 ms | 1,120 |
| Radix tree (pruned) | 0.44 ms | 1,120 |
| Baseline: search each word | 23.3 ms | 433,252 |
| Baseline: unpruned DFS | 1,414 ms | 12,029,640 |

Memory for the full dictionary: trie 997,489 nodes (about 102.7 MB), radix tree 470,130 nodes (about 64.6 MB).

The radix tree saves memory but was slower than the trie in this implementation, because the solver re-queries it from the root at each step. Plots are in `bench/`: `runtime_vs_board.png`, `paths_vs_board.png`, `runtime_vs_dict.png`, `memory.png`. The unpruned baseline is only run up to 4x4 because it is far too slow beyond that.

## Testing

- `test_trie`, `test_radix`: unit tests for insert, contains, prefix queries, duplicates, invalid input, and edge splitting.
- `test_solver`: hand-checked boards, adjacency rules, minimum word length, path validity.
- `test_agree`: on random boards with the real dictionary, all five solver variants must return exactly the same words, and the trie and radix tree must answer prefix and contains queries identically.

## Project layout

- `src/` trie, radix tree, board, solvers, baselines, dictionary loader (C++17)
- `tests/` correctness tests
- `bench/` benchmark program, plot script, CSV results, plots
- `server/` small C++ HTTP server (uses the single-header cpp-httplib)
- `web/` browser front end (HTML/CSS/JS)
- `data/words.txt` word list derived from dwyl/english-words (lowercase, 3-16 letters). It is a permissive list and includes some non-words.

## Notes

Built for the Fall 2026 data structures final project. AI tools were used during development; see `AI_NOTES.md` and `REPORT.md` for details.