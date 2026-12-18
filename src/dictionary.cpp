#include "dictionary.h"
#include <fstream>

std::size_t loadDictionary(const std::string& path, Trie& trie) {
    std::ifstream in(path);
    if (!in) return 0;
    std::string w;
    std::size_t n = 0;
    while (std::getline(in, w)) {
        while (!w.empty() && (w.back() == '\r' || w.back() == ' ')) w.pop_back();
        if (trie.insert(w)) ++n;
    }
    return n;
}