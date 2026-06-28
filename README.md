# Auto-Complete Dictionary (Trie)

A C++ implementation of a dictionary / autocomplete engine built on a **27-way multi-way tree (trie)**. Each word is stored with a frequency, and the dictionary can return the top-N most frequent completions for a given prefix.

## Features

- **Insert** a word along with its frequency.
- **Find** whether a word exists in the dictionary.
- **Predict completions** — given a prefix, return up to N legal completions ranked by frequency (most frequent first).
- Supports **multi-word phrases** containing spaces (e.g. `"app store"`), since space is treated as a valid 27th branch alongside the 26 lowercase letters.
- Reads word/frequency pairs from a `dictionary.txt` file at runtime, with a hard-coded fallback dataset if the file isn't found.

## How it works

- **Trie structure (`MTNode`)**: Each node holds an array of 27 child pointers (`a`–`z` plus space), a flag marking whether it terminates a valid word, the word's frequency, a pointer to its parent, and cached subtree statistics (`maxCount`, `numMax`) used to speed up completion ranking.
- **Indexing**: For a character `c`, its child slot is `c - 'a'` (0–25); the space character maps to index `26`.
- **Completion ranking (`predictCompletions`)**: Starting from the node at the end of the prefix, the trie is traversed and candidate end-of-word nodes are collected into a sorted linked list (`LinkedListNode`), ordered by frequency. The top N are extracted and converted back into full words via `findString`.
- **Memory management**: `deleteAll` and `recursiveDeleteLinkedListNode` recursively free the trie and any temporary linked-list structures, and the destructor cleans up the whole tree.

## Files

| File | Description |
|---|---|
| `DictionaryTrie.hpp` | Class declarations for `DictionaryTrie`, `MTNode`, and `LinkedListNode`. |
| `DictionaryTrie.cpp` | Implementation of insert, find, predictCompletions, and supporting helpers. |
| `main.cpp` | Interactive driver program / test harness. |
| `dictionary.txt` | Sample word-frequency dataset loaded at startup. |

## Building

```bash
g++ -std=c++17 -O2 main.cpp DictionaryTrie.cpp -o autocomplete
```

## Running

```bash
./autocomplete
```

If `dictionary.txt` is present in the working directory, it is loaded automatically and you'll be prompted with a simple menu:

```
0 to exit, 1 to find if word exists in dictionary, 2 to autocomplete word
```

- **Option 1**: enter a word to check whether it exists in the dictionary.
- **Option 2**: enter a prefix and the number of completions you want; the program prints the top matches by frequency.

If `dictionary.txt` is missing, the program falls back to a small hard-coded dataset (`apple`, `banana`, `app store`, etc.) and runs a fixed set of demo queries instead.

## Example

```
Enter word and no of completions
app 3

Completions for app:
Completions: app apple application
```

## Complexity

- **Insert**: O(L) where L is the length of the word (27-way branching keeps lookups independent of dictionary size).
- **Find**: O(L).
- **Predict completions**: O(L + K log K) roughly, where K is the number of candidate words under the prefix subtree, due to the sorted-insert ranking step.

## Possible improvements

- Replace the fixed 27-way array with a more memory-efficient structure (e.g. hash map per node) for sparse alphabets or Unicode support.
- Add case-insensitivity and punctuation handling.
- Persist the trie to disk instead of rebuilding it from `dictionary.txt` on every run.
