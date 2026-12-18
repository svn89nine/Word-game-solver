import csv
import os
import sys
from collections import OrderedDict

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

D = sys.argv[1] if len(sys.argv) > 1 else "bench"
NAMES = {
    "trie": "Trie (pruned)",
    "radix": "Radix tree (pruned)",
    "per_word": "Baseline: search each word",
    "unpruned": "Baseline: unpruned DFS",
}


def read(name):
    with open(os.path.join(D, name)) as f:
        return list(csv.DictReader(f))


def line_plot(rows, xkey, ykey, xlabel, ylabel, title, out, ints=False):
    series = OrderedDict()
    for r in rows:
        series.setdefault(r["algorithm"], []).append((float(r[xkey]), float(r[ykey])))
    plt.figure(figsize=(7, 4.5))
    for algo, pts in series.items():
        pts.sort()
        plt.plot([p[0] for p in pts], [p[1] for p in pts], marker="o",
                 label=NAMES.get(algo, algo))
    plt.yscale("log")
    if ints:
        plt.xticks(sorted({float(r[xkey]) for r in rows}))
    plt.xlabel(xlabel)
    plt.ylabel(ylabel)
    plt.title(title)
    plt.grid(True, alpha=0.3)
    plt.legend()
    plt.tight_layout()
    plt.savefig(os.path.join(D, out), dpi=150)
    plt.close()


b = read("results_boardsize.csv")
line_plot(b, "board_size", "avg_ms", "Board size (n x n)", "Average time (ms, log scale)",
          "Solve time vs board size", "runtime_vs_board.png", ints=True)
line_plot(b, "board_size", "avg_paths_explored", "Board size (n x n)",
          "Paths explored (log scale)", "Search effort vs board size",
          "paths_vs_board.png", ints=True)

d = read("results_dictsize.csv")
line_plot(d, "dict_words", "avg_ms", "Dictionary size (words)",
          "Average time (ms, log scale)", "Solve time vs dictionary size (4x4)",
          "runtime_vs_dict.png")

m = read("results_memory.csv")
xs = [float(r["dict_words"]) for r in m]
fig, ax = plt.subplots(1, 2, figsize=(10, 4))
ax[0].plot(xs, [float(r["trie_nodes"]) for r in m], marker="o", label="Trie")
ax[0].plot(xs, [float(r["radix_nodes"]) for r in m], marker="o", label="Radix tree")
ax[0].set_title("Node count")
ax[1].plot(xs, [float(r["trie_bytes"]) / 1048576 for r in m], marker="o", label="Trie")
ax[1].plot(xs, [float(r["radix_bytes"]) / 1048576 for r in m], marker="o", label="Radix tree")
ax[1].set_title("Approx. memory (MB)")
for a in ax:
    a.set_xlabel("Dictionary size (words)")
    a.grid(True, alpha=0.3)
    a.legend()
plt.tight_layout()
plt.savefig(os.path.join(D, "memory.png"), dpi=150)
print("wrote plots to", D)