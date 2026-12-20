#pragma once

#include <string>
#include <vector>
using namespace std;

class TrieNode {
public:
    TrieNode* children[26];
    bool isEndOfWord;

    TrieNode();
};

class Trie {
private:
    TrieNode* root;

    static void collect(const TrieNode* node, string& word,
                        vector<string>& out, size_t limit);
    static void destroy(TrieNode* node);

public:
    Trie();
    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;
    ~Trie();

    void insertWord(const string& word);
    bool search(const string& word) const;
    vector<string> wordsWithPrefix(const string& prefix,
                                   size_t limit = 10) const;
};
