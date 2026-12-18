# AI Notes

Running log of how AI (Claude) was used on this project, what it got wrong, and what had to be fixed or rejected. This is the raw material for the "AI usage" section of `REPORT.md`.

## How AI was used

- Planning: project structure (C++ core, small C++ HTTP server, browser front end), build order, and what to benchmark.
- Code generation: the first versions of the trie, radix tree, Boggle solver, baseline solvers, tests, benchmark program, plot script, server, and web page.
- Explanation: walkthroughs of how each structure works, so I could explain it at the showcase.
- Everything was built, compiled, and run by me in GitHub Codespaces. I pasted the code in, ran the tests and benchmarks, and reported errors back.

## What the AI got wrong, and what happened

1. **Empty dictionary (CRLF line endings).**
   The command to build `data/words.txt` produced 0 words. The downloaded word list uses Windows-style `\r\n` line endings, and the `grep` filter for lowercase a-z words rejected every line because of the hidden `\r`. I noticed the `0 data/words.txt` output, and the fix was to strip `\r` first with `tr -d '\r'`, which gave 363,794 words. Lesson: check the output of a data-prep step instead of assuming it worked.

2. **Radix tree is slower than the trie in the solver.**
   The generic solver (`solver_generic.h`) calls `hasPrefix(cur)` from the root at every step, so each step costs the length of the current prefix. The trie solver instead moves one node at a time. Measured effect: the radix tree is about 1.2x to 2.7x slower than the trie even though both explore exactly the same number of paths (e.g. 0.437 ms vs 0.234 ms on 4x4 with the full dictionary, 2.198 ms vs 0.820 ms on 6x6). The radix tree does use less memory (470,130 nodes vs 997,489). Not fixed: a cursor-based traversal that remembers its position along an edge would remove the extra cost. This is documented as a limitation in the report.

3. **Wrong date assumed in the plan.**
   The AI gave a 10-day timeline that assumed the showcase was far away; it was actually the next day. I pointed out the time pressure and the plan was cut down to what was essential. Lesson: confirm deadlines before planning.

4. **Compare table showed "1x the trie" for the radix tree.**
   The web page rounded the slowdown ratio to a whole number, so 1.2x displayed as 1x, which was misleading. Fixed in `web/index.html` by showing one decimal place for ratios under 10.

5. **Memory numbers are estimates.**
   `memoryBytes()` multiplies node count by node size (plus long edge labels for the radix tree). The radix nodes still carry a full 26-slot child array, so real savings could be larger with a sparser layout. Benchmarks were run on a shared 2-core Codespace and each point averages 6 random boards, so small differences are noise; the large gaps (hundreds to thousands of times) are not.

6. **Dictionary quality.**
   The word list (dwyl/english-words) is permissive and includes non-words such as abbreviations. The solver is correct with respect to the list, but some "found words" are not real Boggle words. Not fixed.

## Known limitations

- No "Qu" tile support; each tile is a single letter.
- The unpruned baseline is only run up to 4x4 because it is too slow beyond that.
- Scoring in the UI is a simple length-based scheme, not official Boggle scoring.

## How correctness was checked

- Unit tests for the trie and radix tree, and hand-checked boards for the solver (adjacency, no cell reuse, minimum length, path validity).
- `test_agree`: on random boards with the full dictionary, five solver variants (trie, trie via generic code, radix tree, search-each-word, unpruned) must return identical word lists, and the trie and radix tree must answer prefix and contains queries identically.

## What I did myself

set up the repo and Codespace, ran and debugged the builds, found the empty-dictionary bug, tested the web app and the Compare button