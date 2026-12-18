#include <cstdio>
#include <cstdlib>
#include "radix.h"
#include "trie.h"

static int failures = 0;
#define CHECK(cond)                                                    \
    do {                                                               \
        if (!(cond)) {                                                 \
            std::printf("FAIL line %d: %s\n", __LINE__, #cond);        \
            ++failures;                                                \
        }                                                              \
    } while (0)

int main() {
    RadixTree t;
    CHECK(!t.contains("cat"));
    CHECK(t.hasPrefix(""));

    const char* words[] = {"romane", "romanus", "romulus", "rubens",
                           "ruber", "rubicon", "rubicundus"};
    for (const char* w : words) CHECK(t.insert(w));
    CHECK(t.wordCount() == 7);
    for (const char* w : words) CHECK(t.contains(w));

    CHECK(!t.contains("rom"));       // a prefix, not a word
    CHECK(t.hasPrefix("rom"));
    CHECK(t.hasPrefix("roma"));      // ends in the middle of an edge
    CHECK(t.hasPrefix("rubic"));
    CHECK(!t.hasPrefix("romx"));
    CHECK(!t.hasPrefix("x"));
    CHECK(!t.contains(""));

    // Inserting a word that is a prefix of an existing one splits the edge.
    RadixTree u;
    u.insert("carted");
    u.insert("car");
    CHECK(u.contains("car"));
    CHECK(u.contains("carted"));
    CHECK(!u.contains("cart"));
    CHECK(u.hasPrefix("cart"));
    CHECK(u.wordCount() == 2);

    // Extending an existing word.
    RadixTree v;
    v.insert("car");
    v.insert("carted");
    CHECK(v.contains("car") && v.contains("carted") && !v.contains("cart"));

    // Duplicates and invalid input.
    CHECK(v.insert("car"));
    CHECK(v.wordCount() == 2);
    CHECK(!v.insert("Car"));
    CHECK(!v.insert("c4r"));
    CHECK(!v.insert(""));
    CHECK(v.wordCount() == 2);

    // Compression: fewer nodes than a plain trie on the same words.
    Trie plain;
    for (const char* w : words) plain.insert(w);
    CHECK(t.nodeCount() < plain.nodeCount());

    if (failures == 0) std::printf("All radix tests passed\n");
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}