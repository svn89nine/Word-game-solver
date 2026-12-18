#pragma once
#include <array>
#include <cstddef>
#include <string>
#include <vector>

// Standard trie over lowercase a-z. Nodes live in one vector and refer to
// each other by index, which keeps memory compact and easy to measure.
class Trie {
public:
    static constexpr int NONE = -1;

    Trie();

    // Returns false (and inserts nothing) if the word has non a-z characters.
    bool insert(const std::string& word);
    bool contains(const std::string& word) const;
    bool hasPrefix(const std::string& prefix) const;

    std::size_t wordCount() const { return word_count_; }
    std::size_t nodeCount() const { return nodes_.size(); }
    std::size_t memoryBytes() const { return nodes_.size() * sizeof(Node); }

    // Step-by-step traversal API; the Boggle solver will walk the trie
    // one letter at a time using these.
    int root() const { return 0; }
    int child(int node, char c) const;  // NONE if no such edge
    bool isWord(int node) const;

private:
    struct Node {
        std::array<int, 26> next;
        bool is_word = false;
        Node() { next.fill(NONE); }
    };
    std::vector<Node> nodes_;
    std::size_t word_count_ = 0;

    int find(const std::string& s) const;  // node for s, or NONE
};