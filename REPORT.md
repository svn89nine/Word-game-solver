# Word Game Solver

## 1. Project Overview

### Team Members

- Matthew Montepeque-Perry — matthew.montepeque@uri.edu
- Ethan Zall — ezall@uri.edu

### TA or Instructor Consultation

[Name of the TA or instructor consulted, and when the discussion took place.]

### GitHub Repository

[https://github.com/svn89nine/Word-game-solver.git](https://github.com/svn89nine/Word-game-solver.git)

---

## 2. Problem

### Boggle word finder

This project develops a Boggle word-finding tool that finds all suitable words that can be made from a set of letters. Users may either define their own Boggle board or have one randomly generated. Words are then identified by ‘traversing’ across neighboring squares on the board. Letters may be connected in horizontal, vertical and diagonal directions. Each square may only be used once per word and words need to be of a specified minimum length.

As boards get bigger, there are many potential routes that may be taken. For many of these routes, however, the letters do not form any recognized words – and so checking all routes can prove to be resource-intensive. To overcome this issue, two types of dictionaries – namely a trie and a radix tree – have been implemented in C++. These allow the program to determine if a given string of letters can still form a recognized word and so enable early termination of routes where this is no longer possible. Thus, not all possible letter routes need to be analyzed.

Both Boggle players and those studying data structures, recursion and optimization will find this project useful. Furthermore, the project shows how four different methods may be used to solve a given Boggle board – and compares their effectiveness. A web-based version of the application enables users to both define and randomly generate a Boggle board. Words are then identified, and specific routes taken to construct them can be emphasized. A further facility allows users to compare the effectiveness of four different methods for solving Boggle boards.

---

## 3. Design

### Trie

An efficient solver uses a data structure known as a trie. Words are added to a trie, and nodes are shared where words have a common prefix. Each node is connected to another node via a letter. For example, both CAT and CAR (and also CART) share the first two letters – CA – and so only one copy of these letters needs to be stored within a trie. Diverging words create new nodes.

#### Code

Both the header and source code for the trie can be found in `src/trie.h` and `src/trie.cpp`. Each node holds an array of 26 integers (for each letter of the alphabet) and a flag called `is_word` which shows whether a word ends at that node. Rather than dynamically allocating separate nodes, nodes are stored within a `std::vector`. Links between nodes are specified using indexes into this vector. A -1 index means that there is no child node for that position. As mentioned previously, this method avoids dynamic node allocation and makes it easier to count nodes and measure memory usage.

#### Operations

There are three key operations that can be performed on a trie:

- **Insert:** A word is inserted by starting at the root node and then either creating or navigating to the appropriate child nodes for each letter in that word. The last node reached is then flagged to show that it marks the end of a word from the dictionary.
- **Contains:** Using the letters in a given string, this operation navigates through a trie and checks whether the last reached node is flagged as the end of a word.
- **HasPrefix:** This operation checks whether a particular sequence of letters forms part of a path through a trie (without requiring that it forms a full word). As mentioned above, the `hasPrefix` operation is particularly useful for the solver since it lets it spot and discard dead-end search routes early.

### Radix Tree

A radix tree (defined in `src/radix.h` and `src/radix.cpp`) is a further refinement of a trie – rather than placing each character on a separate node link, groups of characters can be combined to form a single link labeled with a string. For example, four links in a trie containing the letters C, A, R and T could be replaced by a single link labeled ‘CART’.

When inserting new words into a radix tree, words may partially overlap with existing links. For example, if the word CARTED is inserted first and then CAR, the existing link has to be split at the common section (CAR) so that CAR can be recognized as a word – while keeping the rest of the link (TED). Radix trees also allow both full word and prefix searches – and require fewer nodes than a standard trie, reducing the amount of memory needed to store a dictionary.

### Board Search and Backtracking

As mentioned above, a depth-first search (DFS) approach is used to search the board. Starting at each cell, neighboring cells are explored to generate potential words. Throughout the search process, the solver keeps track of:

- An array to note which cells have already been used to construct a word.
- A string to hold the characters which make up a word as it is constructed.
- A list of board cell positions which have been used to construct a word.
- A list of recognized words together with their associated lists of board positions.

When visiting a board cell, the solver notes that it has been visited, appends the cell’s character to the word, and adds the position to the list. It then checks if the constructed word is a word in the dictionary.

For each of the eight surrounding cells, the solver ignores any cells which lie outside the board or which have already been visited. For the trie-based solver, it also checks if there is a child node for the next character at the current node. If not, it stops exploring that branch.

Once all surrounding cells have been processed, the solver then ‘backtracks’ – removing the last character and board position from its lists and resetting that board cell to unvisited. Other search routes can then also use this cell (but will not use it more than once per word).

### Prefix Pruning

Prefix pruning is key to optimizing the solution. Without it, the DFS process would continue to explore routes where the letters cannot form any dictionary words. For example, if the current letters are XQ, and there are no dictionary words starting with these letters, there is no need to explore further cells along that route. The solver can then stop exploring that route.

Again using the trie, the solver checks if there is a child node for the next letter at the current node. If that node doesn't exist, that route is ignored – avoiding the need to repeatedly scan the whole dictionary and cutting down the number of routes explored.

While the trie-based solver tracks its current node as it searches the board, the more general solver used with the radix tree checks the whole of the current word prefix using a `hasPrefix` function. Each check starts at the root node. As noted later, this makes a key difference to how the two solvers perform.

### Application

The application has both C++ and web components. The C++ component manages the dictionaries, game board, and solution methods, and also implements an HTTP server (`server/server.cpp`). There are three key endpoints provided by this server:

- `/solve` – runs one of the solution methods and returns any resulting information.
- `/compare` – runs all of the solution methods and returns comparison details.
- `/info` – provides details regarding both the dictionary and data structures.

The web component (`web/index.html`) enables players to define (or randomly generate) a game board and ask for solutions. It can also show solutions and highlight which cells correspond to particular words. Players may also compare the various solution methods. To interact with the application, browsers send HTTP requests to the server which then sends back information in JSON format. This information is then used by the web component to present and animate solutions.

---

## 4. Complexity Analysis

### Complexity

Below we analyze key processes and provide their time and space complexities. We let:

- **L** – be the length of a word/prefix,
- **D** – be the number of words in a dictionary,
- **N** – be the sum of lengths of all dictionary words,
- **B** – be the number of cells on a board, and
- **K** – be the longest path length.

### Trie

Inserting words and both word and prefix searches can all be performed in `O(L)` time since each character is examined in turn. For the trie used here, each character is looked up in an array, which takes constant time. As such, constructing a trie from a dictionary takes `O(N)` time, where N is the sum of all word lengths in the dictionary.

Each unique prefix is represented once within the trie. Each node also holds an array of 26 entries specifying which (if any) child nodes exist for each letter. As there are a fixed number of letters in the alphabet, the space taken by the trie is often given as `O(V)`, where V is the number of nodes.

### Radix Tree

Both inserting words and searching for words and prefixes involve analyzing characters in a given input and comparing these with the (compressed) labels on tree edges. As with the trie, this usually takes `O(L)` time – although the precise time will also depend on how many edge comparisons are made and how the tree is traversed. The radix tree is constructed by analyzing both the dictionary and common prefixes. Again, space depends on the number of nodes and information held for tree edges.

While the radix tree does merge sequences of single-child nodes to minimize the number of nodes, this does not ensure that searches will be quicker. The general-purpose solver used for this problem continues to test prefixes starting at the root and adds extra overhead.

### Board Search

A depth-first search is used to explore the board. From any given cell there are at most eight adjacent cells. However, after making a move, a cell may not be reused and so at most seven options remain for subsequent moves. An approximate worst-case time to explore all paths of length up to K on a B-cell board is:

```
O(B · 8 · 7^(K-1))
```

The real number of paths is constrained by both the board and maximum word length. Prefix-based pruning stops the solver from following paths which cannot generate words from the dictionary – thus limiting the search. Again, the extent to which paths are pruned will vary according to both the board and dictionary. Still, our experiments show that there is considerable benefit in using such pruning.

A recursive approach uses `O(K)` space to hold information relating to the recursion, current word and path, and cells already used (excluding both the dictionary and saved solutions). A further `O(B)` space is needed for a visited array relating to the board.

For the ‘search each word’ approach, the board is searched for each word in the dictionary. Both the number of dictionary words and the cost of each board search affect this process.

The un-pruned depth-first search does not use prefix-based pruning and so its running time increases quickly with increasing board size.

---

## 5. Evaluation

### Comparing methods

Two alternative methods were also analyzed – ‘Search each word’, which searches for each word on the board, and ‘Unpruned DFS’, which explores all paths on the board and tests if the generated string can be found in a hash set (without using any prefix-based pruning). All four methods were tested using the same dictionary and boards. A benchmarking program is provided (`bench/bench.cpp`), and output is saved in CSV format in the `bench/` directory. Six different random boards were used for each benchmark.

### Main benchmarks

Below is a summary of average performance figures for 4x4 boards using the complete dictionary of 363,794 words.

| Algorithm | Average Runtime | Paths Explored |
|---|---|---|
| Trie-pruned DFS | 0.2341 ms | 1,120 |
| Radix-pruned DFS | 0.4371 ms | 1,120 |
| Search each word | 23.2960 ms | 433,251.8 |
| Unpruned DFS | 1,414.0 ms | 12,029,640 |

### Trie-based approach

A trie-based approach is around 100 times faster than searching each word and about 6,000 times faster than unpruned depth-first search (DFS) for this problem. Only around 1,120 paths are analyzed by both the trie and radix approaches – compared to over 12 million analyzed by unpruned DFS. Prefix pruning stops the enhanced approaches from analyzing potential paths which cannot form valid dictionary words.

Both the trie and radix approaches also produce the same average number of words for given test problems. This confirms that the speed difference isn't just because one approach is finding fewer words.

### Board and dictionary size

Larger boards result in more potential paths and so cause search approaches to perform more work. Still, the trie-based approach continues to outperform both baseline approaches. For example, using the complete dictionary, the trie approach takes on average around 0.25ms and 0.82ms to solve 4×4 and 6×6 boards, respectively. The radix approach takes around 0.43ms and 2.20ms for these board sizes.

Increasing the dictionary size also causes runtimes to increase. For instance, the average time taken by the trie approach rises from around 0.093ms (for 36,379 words) to 0.234ms (for 363,794 words). Similarly, the search-each-word approach takes on average 3.51ms and 23.30ms for these two cases.

### Memory

Again, using the full dictionary reveals differing memory requirements for the two approaches.

| Structure | Nodes | Estimated Memory |
|---|---|---|
| Trie | 997,489 | 102.7 MiB |
| Radix Tree | 470,130 | 64.6 MiB |

### Radix tree

The radix tree also requires fewer nodes and has reduced memory requirements. However, it is slower than the trie. Both search the same number of board routes, but the radix tree re-checks prefixes from the start (root) node – rather than tracking where it is on a route. A ‘cursor’ could be used to store the position on a route and avoid re-checking prefixes from the root node, reducing that overhead.

### Benchmarking

Four graphs were produced based on benchmark data:

- Figure 1 – Time taken vs. board size for various solvers.
- Figure 2 – Number of board routes analyzed with increasing board size.
- Figure 3 – Time taken with increasing dictionary size.
- Figure 4 – Memory required for both trie and radix trees.

Only 4×4 boards are tested for the un-pruned version since times become too large to effectively test larger boards.

**Figure 1** – Time taken vs. board size

![Figure 1: Time taken vs. board size](bench/runtime_vs_board.png)

**Figure 2** – Number of board routes analyzed vs. board size

![Figure 2: Paths explored vs. board size](bench/paths_vs_board.png)

**Figure 3** – Time taken vs. dictionary size

![Figure 3: Time taken vs. dictionary size](bench/runtime_vs_dict.png)

**Figure 4** – Memory required for trie and radix tree

![Figure 4: Memory required for trie and radix tree](bench/memory.png)

### Testing

Correctness was verified using automated unit tests and manually tested boards. Different versions of the solvers were also compared. Both the trie and radix tree were tested to confirm that words can be added and looked up and that prefix information is obtained. They were also tested to confirm appropriate responses to duplicate and non-valid words and to confirm that the radix tree splits edges correctly. Solver tests confirmed that adjacent board squares are recognized, a minimum word length is enforced and that cells are not re-used. Validity of solutions was also confirmed.

A test program (`test_agree`) compares five different solvers (specialized trie, general trie, radix, search-each-word and un-pruned depth-first search) on randomly selected boards using the actual dictionary. All five solvers must produce the same set of words, and the trie and radix trees must provide consistent responses to word and prefix queries.

The dictionary used is a relatively open list of English words – sourced from dwyl/english-words. It does contain some abbreviations and dubious words. Again, although the solver works correctly with respect to this dictionary, some of the words provided may not be recognized as valid Boggle words. The benchmarks and tests use this list, while the live demo uses a cleaner Scrabble-style word list (ENABLE, `data/words_enable.txt`) so that fewer non-words appear. This version of the solver also does not recognize a ‘Qu’ square – each board square contains just one letter.

To summarize, prefix pruning greatly improves search performance. The trie provides the fastest solving times in the current version, and the radix tree reduces the estimated memory required.

---

## 6. AI Usage

### AI support

An AI (Claude) was used to help define and design aspects of this project and to provide initial code. It was also used to describe key aspects of both data and algorithms and to assist in analyzing and solving problems. AI was used to support creation of the first versions of a range of project components – the trie and radix tree, Boggle solution, basic algorithms, test cases and benchmarking code, together with scripts for producing graphs and setting up an HTTP server and web front-end. Also, it was used to analyze the working of these components to support understanding ahead of presenting work on the project.

Neither generated code nor advice was taken as correct. Instead, the project was developed, compiled and tested within GitHub Codespaces and any problems were relayed to the AI. Suggestions were then verified against program behavior.

### Problems to address

#### Empty dictionary

A first command to create a dictionary resulted in an empty list of words. A downloaded file contained lines separated by Windows line terminators (CRLF), and these were filtered out by the command due to the presence of invisible ‘return’ characters. The problem was recognized by analyzing the number of words generated. The return characters were then removed using `tr -d '\r'` to restore the correct set of 363,794 words.

#### Radix tree

The AI-created general Boggle solution made repeated calls to a function to test for prefixes – always starting from the root of the tree. As a result, both solvers analyzed exactly the same number of routes, yet the radix tree solution was found to be around 1.2 to 2.7 times slower than the dedicated trie solution. Although not fully resolved, a method involving a ‘cursor’ was recognized as a potential way to improve the radix tree.

#### Project schedule

An AI-produced schedule wrongly assumed that ten days were available prior to presenting work. In fact, the presentation took place just the next day, and the schedule had to be condensed to concentrate on key areas – developing, testing and preparing for the project presentation.

#### Confusing display

Initially, the web-based project interface rounded the factors by which the radix solution slowed compared to the trie solution. For example, a radix solution slowing by around 1.2 times was shown as 1 times slower than the trie. The display was subsequently modified to show one decimal place for factors less than 10.

#### Memory usage

Memory usage has been estimated based on the number of nodes, their size and information stored for edges in the radix tree. Note that radix tree nodes also maintain a complete 26-element array for storing sub-nodes – so further memory savings may be achievable.

#### Dictionary quality

Rather than taking for granted that all words returned by the dictionary are valid Boggle words, this issue was recognized. The Boggle solution was validated using the provided dictionary.

#### Additional constraints

Data was collected on a shared two-core Codespace, and each data point represents an average across six randomly generated boards. Because of this, minor variations may occur between different runs due to differing environmental conditions. However, far more important are the substantial variations in speeds between the enhanced solutions and basic solutions.

To summarize, while AI supported both project development and understanding, separate work was undertaken to test and analyze the project and determine which AI suggestions to adopt. Both the implemented solution and associated performance information were verified by developing, testing and running benchmarks.

---

## 7. Team Contributions

- **Matthew Montepeque-Perry** - Created repo, prompted Claude to create code skeleton. Committed code into github repo. Corrected code and fixed bugs, presented the project program, and reviewed the report.
- **Ethan Zall** - Came up with project proposal, presented the project program, and put together the report
