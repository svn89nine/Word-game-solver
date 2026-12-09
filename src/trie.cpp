#include "trie.h"

Trie::Trie() { nodes_.emplace_back(); }  // node 0 is the root

bool Trie::insert(const std::string& word) {
    if (word.empty()) return false;
    for (char c : word)
        if (c < 'a' || c > 'z') return false;

    int cur = root();
    for (char c : word) {
        int idx = c - 'a';
        if (nodes_[cur].next[idx] == NONE) {
            nodes_.emplace_back();  // may reallocate, so don't hold references
            nodes_[cur].next[idx] = static_cast<int>(nodes_.size()) - 1;
        }
        cur = nodes_[cur].next[idx];
    }
    if (!nodes_[cur].is_word) {
        nodes_[cur].is_word = true;
        ++word_count_;
    }
    return true;
}

int Trie::child(int node, char c) const {
    if (node == NONE || c < 'a' || c > 'z') return NONE;
    return nodes_[node].next[c - 'a'];
}

bool Trie::isWord(int node) const {
    return node != NONE && nodes_[node].is_word;
}

int Trie::find(const std::string& s) const {
    int cur = root();
    for (char c : s) {
        cur = child(cur, c);
        if (cur == NONE) return NONE;
    }
    return cur;
}

bool Trie::contains(const std::string& word) const {
    return !word.empty() && isWord(find(word));
}

bool Trie::hasPrefix(const std::string& prefix) const {
    return find(prefix) != NONE;
}