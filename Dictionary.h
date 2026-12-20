#pragma once

#include <string>
#include <set>
#include <vector>
#include "Trie.h"
using namespace std;

class Dictionary {
private:
    set<string> words;
    Trie trie;

    static string normalize(const string& input);
    static bool valid(const string& word);

public:
    bool loadDictionary(const string& filename);
    bool addWord(const string& input, const string& filename);
    bool isWordPresent(const string& input) const;
    void displayWords() const;
    size_t getWordCount() const;
    vector<string> getAllWords() const;
    vector<string> getWordsWithPrefix(const string& input,
                                      size_t limit = 10) const;
};
