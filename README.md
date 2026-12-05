# TruthLens - News Credibility Analyzer (Group 15)

## Purpose
Fake and misleading news spreads easily because readers cannot check every article themselves.
TruthLens is a C++ console program that shows how a system for this problem could be built with
**data structures**. It stores news articles, gives each one a credibility score with fixed rules,
links related articles together and flags the ones that look misleading.

There is no AI and no internet. Everything is simulated: articles are typed in (or preloaded) and the
program applies simple `if/else` rules. The aim of the project is to show how well five data structures
(hash table, linked list, binary search tree, graph and min-heap) work together. All five are written by
hand, with no STL containers (`vector`, `map`, `list`) in the core logic.

## What the program can do
- Add an article and score it automatically
- Search an article by ID
- Show all articles
- Show articles sorted from the lowest to the highest score
- Show the related stories of an article
- Show the 3 most suspicious articles
- Show all flagged (misleading) articles

## How it works
Every article follows the same journey, and each step uses one data structure:

| Step | What happens | Data structure |
|---|---|---|
| 1. Add | The user enters ID, title, source, author, content and keywords. The article is stored by ID. | Hash table, linked list (keywords) |
| 2. Evaluate | The scoring rules are applied and the score is saved inside the article. | Hash table (trusted sources) |
| 3. Sort | The article is inserted by score. | Binary search tree |
| 4. Connect | The article becomes a node and gets an edge to every older article that shares 2 or more keywords. | Graph |
| 5. Rank | The article is pushed into the heap, so the lowest score is always on top. | Min-heap |
| 6. Flag | If the score is below 40, the article is also added to the flagged list. | Linked list |

After that the menu is used to search, sort, find related stories and view the suspicious and flagged articles.

### Example
| Title | Source | Author | What happens | Score |
|---|---|---|---|---|
| "SHOCKING!!! You won't believe this" | RandomBlog | none | unknown source, no author, clickbait, "!!!" | 5 - Flagged |
| "Government announces new budget" | BBC | Ali Khan | trusted source, author present | 80 - Credible |

## Menu
| Option | Action | Structure used |
|---|---|---|
| 1 | Add article (scores it automatically) | Hash table, BST, graph, heap, flagged list |
| 2 | Search article by ID | Hash table |
| 3 | Show all articles | Hash table |
| 4 | Show articles sorted by score | BST (in-order) |
| 5 | Show related stories of an article | Graph (BFS) |
| 6 | Show top 3 most suspicious articles | Min-heap |
| 7 | Show all flagged articles | Linked list |
| 0 | Exit | - |

Eight sample articles are preloaded at start, so every option can be tried straight away.

## Data structures used
| Structure | File | What it is used for |
|---|---|---|
| Hash table with chaining (11 buckets, `id % 11`) | `hashtable.h` | stores every article by ID; search by ID and duplicate ID check |
| Hash table with chaining (11 buckets, sum of letters `% 11`) | `sourcetable.h` | list of trusted sources (BBC, Dawn, Reuters, Geo News) |
| Singly linked list | `keywords.h`, `flagged.h` | keywords of each article; list of flagged articles |
| Binary search tree (key = score) | `bst.h` | keeps articles ordered by score; in-order traversal prints lowest to highest |
| Graph (adjacency lists) | `graph.h` | two articles are connected when they share 2 or more keywords |
| BFS and DFS | `traversal.h` | BFS prints related stories with their distance; DFS prints the same group going deep first |
| Min-heap (array, key = score) | `heap.h` | the lowest score article is always at the top, so the most suspicious ones come out first |

Notes on the implementation:
- Every article is created once with `new` and all structures store a pointer to it. The array `all[]` keeps the articles in the order they were added, and the position in this array is the vertex number of the article in the graph.
- In the BST an article with a smaller score goes left, an equal or larger score goes right.
- Hash table chains and keyword lists add new nodes at the end; the source table adds at the front of the chain.
- `showSuspicious(n)` works on a copy of the heap, so showing the top 3 never changes the real heap.

## Credibility scoring
Every article starts at 50 points. `evaluate()` applies these rules:

| Rule | Points |
|---|---|
| Source is in the trusted table | +20 |
| Source is not in the trusted table | -10 |
| Author is given | +10 |
| Author is empty | -10 |
| Title contains a clickbait word (shocking, unbelievable, you won't believe, secret, exposed, miracle) | -15 |
| Title is all capitals or contains `!!!` | -10 |

The lowest possible score is 5 and the highest is 80. The label is chosen from the score:

| Score | Label |
|---|---|
| below 40 | Flagged (misleading) - also added to the flagged list |
| 40 to 59 | Questionable |
| 60 and above | Credible |

Worked example: "SHOCKING!!! You won't believe this", source RandomBlog, no author.
Start 50, unknown source -10 (40), no author -10 (30), clickbait -15 (15), shouting title -10 (5). Final score 5, flagged.

## Sample articles
| ID | Title | Source | Score | Label |
|---|---|---|---|---|
| 1 | Government announces new budget | BBC | 80 | Credible |
| 2 | Inflation rises as budget passes | Dawn | 80 | Credible |
| 3 | SHOCKING!!! Secret cure exposed | HealthBuzz | 5 | Flagged |
| 4 | Miracle diet melts fat in days | FitDaily | 35 | Flagged |
| 5 | New cricket series announced | Geo News | 80 | Credible |
| 6 | You won't believe what this star did | CelebGossip | 15 | Flagged |
| 7 | Doctors discuss benefits of walking | Reuters | 60 | Credible |
| 8 | Local blog says budget is a lie | CityBlog | 50 | Questionable |

Related stories in the sample data: 1 - 2 (budget, economy), 1 - 8 (budget, government) and 3 - 4 (health, cure). Articles 5, 6 and 7 have no related story.

Expected results with the sample data:
- Sorted list (lowest to highest): 3, 6, 4, 8, 7, then 1, 2, 5 (all 80, in the order they were added)
- Top 3 most suspicious: 3, 6, 4
- Flagged list: 3, 4, 6 (in the order they were added)

## How an article is registered
`registerArticle()` in `main.cpp` sends every new article through all the structures in this order:
1. Reject it if 50 articles are already stored (`MAX`).
2. Insert it into the article hash table; reject it if the ID already exists.
3. Give it the next index and store it in `all[]`.
4. `evaluate()` calculates the score.
5. Insert it into the BST.
6. `connectArticle()` links it to every older article that shares 2 or more keywords.
7. Insert it into the min-heap.
8. If the score is below 40, add it to the flagged list.

## Time complexity
n = number of articles, k = keywords per article, V and E = vertices and edges of the graph.

| Operation | Time |
|---|---|
| Search by ID | O(1) average, O(n) worst case (one long chain) |
| Insert into BST | O(log n) average, O(n) worst case (the tree is not balanced) |
| Heap insert / extract the minimum | O(log n) |
| Show top 3 | copy of the heap, then 3 extractions: O(n) |
| Connect a new article to the graph | O(n * k * k) |
| BFS / DFS | O(V + E) |
| Add to the flagged list or to a keyword list | O(length of the list) |

## Project files
| File | Contents |
|---|---|
| `structs.h` | node and article classes, `MAX`, helper functions |
| `keywords.h` | keyword linked list, `countCommon`, article printing |
| `flagged.h` | flagged articles linked list |
| `hashtable.h` | article hash table |
| `sourcetable.h` | trusted sources hash table |
| `evaluate.h` | scoring rules, `hasClickbait`, `isShouting` |
| `bst.h` | binary search tree |
| `graph.h` | graph and `connectArticle` |
| `traversal.h` | BFS (`showRelated`) and DFS |
| `heap.h` | min-heap |
| `menu.h` | menu, safe number input and the handlers of options 2 to 7 |
| `main.cpp` | `registerArticle`, `addArticle`, sample data and the menu loop |
| `TruthLens.exe` | ready-built Windows version of the program |

## Build and run
On Windows, double-click `TruthLens.exe`, or compile it yourself:
```
g++ main.cpp -o truthlens
truthlens            (Linux / Mac: ./truthlens)
```
All the code is in header files, so only `main.cpp` needs to be compiled.

## Input handling and limitations
- `readInt()` reads a whole line and asks again if the input is empty, has a non-digit or is longer than 8 digits, so a letter never breaks the menu.
- A duplicate ID is rejected with a message (checked both before reading the other fields and again at registration).
- At most 50 articles can be stored (`MAX`); there is no delete or edit option.
- Data lives in memory only; nothing is saved to a file and the nodes are not freed on exit.
- The BST is not balanced, so inserting articles in sorted score order makes it behave like a linked list.
- Some helpers are written for completeness but have no menu option: `searchFlagged`, `searchByScore`, `Graph::display` and `dfs`.
- `system("pause")` at the end of `main()` is Windows specific.

## Possible improvements
Use an AVL tree to keep the BST balanced, read and save articles in a file, add delete and edit options,
and use real text analysis instead of fixed rules.
