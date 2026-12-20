# Spell Checker – Data Structures Project

## Slide 1 – Project Overview
A C++ console application that checks English spelling using a dictionary and data structures.

## Slide 2 – Main Objectives
- Load and maintain a large English word list.
- Search words efficiently.
- Detect misspelled words in sentences.
- Suggest likely corrections.
- Complete words from a typed prefix.

## Slide 3 – Data Structures and Algorithms
- Trie: stores words and supports character-by-character lookup.
- Set: keeps unique words in sorted order for display and suggestion candidates.
- Edit Distance: estimates how many insertions, deletions, substitutions or adjacent swaps separate two words.

## Slide 4 – Team Responsibilities
- Member 1: Trie implementation.
- Member 2: Dictionary loading, adding, displaying and counting.
- Member 3: Spell-checking and tokenization.
- Member 4: Correction suggestions and auto-completion.
- Member 5: Main menu, integration, testing and documentation.

## Slide 5 – Program Workflow
1. Load dictionary.txt.
2. Insert valid words into the Trie.
3. Read the user's menu choice and input.
4. Search/check the input.
5. If misspellings exist, calculate and display suggestions.
6. For a prefix, traverse the Trie and display matching words.

## Slide 6 – Main Menu
1 Add word | 2 Search | 3 Display dictionary | 4 Word count
5 Check sentence + suggestions | 6 Suggest one word
7 Auto-complete | 8 Exit

## Slide 7 – Testing
Demonstrate a correct word, an unknown word, a misspelled sentence, a correction suggestion, prefix completion, and adding a word that persists after restart.

## Slide 8 – Limitations and Future Work
- Current word storage supports English a-z.
- Suggestions scan dictionary candidates and may be optimized for larger dictionaries.
- Future improvements: ranking by word frequency, richer language support, GUI, and faster candidate filtering.

## Slide 9 – Conclusion
The project combines Trie search, dictionary management, spell checking, edit-distance suggestions and prefix completion in one integrated C++ application.
