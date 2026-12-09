#include <cstdio>
#include <cstdlib>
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
    Trie t;
    CHECK(t.wordCount() == 0);
    CHECK(!t.contains("cat"));

    CHECK(t.insert("cat"));
    CHECK(t.insert("car"));
    CHECK(t.insert("cart"));
    CHECK(t.wordCount() == 3);

    CHECK(t.contains("cat"));
    CHECK(t.contains("cart"));
    CHECK(!t.contains("ca"));      // prefix only, not a word
    CHECK(!t.contains("cats"));
    CHECK(!t.contains(""));

    CHECK(t.hasPrefix("ca"));
    CHECK(t.hasPrefix("cart"));
    CHECK(!t.hasPrefix("dog"));

    CHECK(t.insert("cat"));        // duplicate doesn't change the count
    CHECK(t.wordCount() == 3);

    CHECK(!t.insert("Cat"));       // invalid characters rejected
    CHECK(!t.insert("c4t"));
    CHECK(!t.insert(""));
    CHECK(t.wordCount() == 3);

    // Shared prefixes share nodes: root + c,a,t,r,t = 6 nodes
    CHECK(t.nodeCount() == 6);

    // Step-by-step traversal
    int n = t.root();
    n = t.child(n, 'c');
    n = t.child(n, 'a');
    n = t.child(n, 'r');
    CHECK(t.isWord(n));
    CHECK(t.child(n, 'z') == Trie::NONE);

    if (failures == 0) std::printf("All trie tests passed\n");
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}