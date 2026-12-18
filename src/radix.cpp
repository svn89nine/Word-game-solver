#include "radix.h"

RadixTree::RadixTree() { nodes_.emplace_back(); }  // node 0 = root, empty label

bool RadixTree::insert(const std::string& word) {
    if (word.empty()) return false;
    for (char c : word)
        if (c < 'a' || c > 'z') return false;

    int cur = 0;
    std::size_t i = 0;
    while (i < word.size()) {
        int idx = word[i] - 'a';
        int ch = nodes_[cur].next[idx];

        if (ch == NONE) {  // no edge starts with this letter: add a leaf
            Node leaf;
            leaf.label = word.substr(i);
            leaf.is_word = true;
            nodes_.push_back(leaf);
            nodes_[cur].next[idx] = static_cast<int>(nodes_.size()) - 1;
            ++word_count_;
            return true;
        }

        const std::string label = nodes_[ch].label;  // copy: vector may grow
        std::size_t k = 0;  // length of the common prefix of label and word[i..]
        while (k < label.size() && i + k < word.size() && label[k] == word[i + k]) ++k;

        if (k == label.size()) {  // whole edge matches: descend
            cur = ch;
            i += k;
            continue;
        }

        // Partial match: split the edge at k.
        Node mid;
        mid.label = label.substr(0, k);
        mid.next[label[k] - 'a'] = ch;
        nodes_.push_back(mid);
        int midIdx = static_cast<int>(nodes_.size()) - 1;
        nodes_[ch].label = label.substr(k);
        nodes_[cur].next[idx] = midIdx;
        cur = midIdx;
        i += k;
        // If the word is used up, `mid` becomes the word's node (loop exits).
        // Otherwise the next iteration adds a leaf under `mid`.
    }

    if (!nodes_[cur].is_word) {
        nodes_[cur].is_word = true;
        ++word_count_;
    }
    return true;
}

bool RadixTree::walk(const std::string& s, int& node, bool& atBoundary) const {
    int cur = 0;
    std::size_t i = 0;
    while (i < s.size()) {
        char c = s[i];
        if (c < 'a' || c > 'z') return false;
        int ch = nodes_[cur].next[c - 'a'];
        if (ch == NONE) return false;
        const std::string& label = nodes_[ch].label;
        std::size_t m = label.size() < s.size() - i ? label.size() : s.size() - i;
        if (label.compare(0, m, s, i, m) != 0) return false;
        i += m;
        if (m < label.size()) {  // s ended in the middle of this edge
            node = ch;
            atBoundary = false;
            return true;
        }
        cur = ch;
    }
    node = cur;
    atBoundary = true;
    return true;
}

bool RadixTree::contains(const std::string& word) const {
    if (word.empty()) return false;
    int node;
    bool boundary;
    return walk(word, node, boundary) && boundary && nodes_[node].is_word;
}

bool RadixTree::hasPrefix(const std::string& prefix) const {
    int node;
    bool boundary;
    return walk(prefix, node, boundary);
}