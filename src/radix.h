#pragma once
#include <array>
#include <cstddef>
#include <string>
#include <vector>

// Radix tree (compressed trie) over lowercase a-z. Each edge carries a whole
// string label instead of one letter, so chains of single-child nodes collapse.
class RadixTree {
public:
    static constexpr int NONE = -1;

    RadixTree();
    bool insert(const std::string& word);
    bool contains(const std::string& word) const;
    bool hasPrefix(const std::string& prefix) const;

    std::size_t wordCount() const { return word_count_; }
    std::size_t nodeCount() const { return nodes_.size(); }
        std::size_t memoryBytes() const {
        std::size_t b = nodes_.size() * sizeof(Node);
        for (const auto& n : nodes_)
            if (n.label.size() > 15) b += n.label.size();  // long labels live on the heap
        return b;
    }

private:
    struct Node {
        std::string label;  // text on the edge leading INTO this node
        std::array<int, 26> next;
        bool is_word = false;
        Node() { next.fill(NONE); }
    };
    std::vector<Node> nodes_;
    std::size_t word_count_ = 0;

    // Walks s from the root. Returns false if s leaves the tree. On success,
    // `node` is the last node touched and `atBoundary` tells whether s ended
    // exactly on that node (true) or partway along its edge (false).
    bool walk(const std::string& s, int& node, bool& atBoundary) const;
};