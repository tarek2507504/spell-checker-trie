SPELL CHECKER - FINAL TEAM PROJECT (MEMBERS 1-5)
==================================================

PROJECT OVERVIEW
A console-based English spell checker. It loads a word list, stores words
in a Trie, checks user text, suggests corrections using edit distance, and
completes words from a typed prefix.

TEAM RESPONSIBILITIES
1. Member 1 - Trie data structure: insert, search, prefix traversal.
2. Member 2 - Dictionary management: load, add, display, count, persistence.
3. Member 3 - Spell checking: tokenize text and identify unknown words.
4. Member 4 - Suggestions and auto-completion: edit distance and prefix lookup.
5. Member 5 - Main program, menu, integration, input/output, testing and docs.

FILES
Main.cpp        Member 5: integrated menu and application entry point.
Trie.h          Member 1: Trie implementation with prefix lookup.
Dictionary.h    Member 2: dictionary operations and Trie integration.
SpellChecker.h  Member 3: spell-check implementation supplied by the team.
Suggester.h     Member 4: suggestions/autocomplete declarations.
Suggester.cpp   Member 4: suggestions/autocomplete implementation.
dictionary.txt English dictionary word list.

VISUAL STUDIO SETUP
1. Extract this ZIP.
2. Create/open a C++ Console App project.
3. Add Main.cpp and Suggester.cpp under Source Files.
4. Add Trie.h, Dictionary.h, SpellChecker.h and Suggester.h under Header Files.
5. Put dictionary.txt in the project folder.
6. Project > Properties > Configuration Properties > Debugging:
   Working Directory = $(ProjectDir)
7. Make sure there is only one active file containing int main().
8. Use C++17 (Project Properties > C/C++ > Language > C++ Language Standard).
9. Build > Rebuild Solution, then Ctrl+F5.

MENU
1 Add word                 5 Check sentence + suggestions
2 Search word              6 Suggest corrections for one word
3 Display all words        7 Auto-complete prefix
4 Word count               8 Exit

TEST PLAN
- Search for a known dictionary word (e.g. apple).
- Search for a made-up word (e.g. qzxwv).
- Check: "Hello wrold, this is a sentense with erors."
- Try correction suggestions for "appl".
- Try prefix completion for "comp".
- Add a new word such as "chatgpt", search for it, exit and restart.
  The added word should still be present because it is appended to dictionary.txt.

DESIGN NOTES / LIMITATIONS
- Trie and dictionary entries support lowercase English letters a-z.
  Dictionary converts uppercase to lowercase and skips entries containing
  punctuation, apostrophes, digits or other non-a-z characters.
- SpellChecker handles sentence tokenization and common contractions
  according to its documented implementation.
- Suggestions compare a misspelling with the dictionary using edit distance.
  The implementation scans the dictionary candidates, so suggestion generation
  may take longer than Trie search on a large word list.
- Auto-completion uses Trie prefix traversal and returns up to 10 matches.
- This is a console application, not a graphical interface.
