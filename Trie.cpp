#include "Trie.h"

TrieNode::TrieNode() : isEndOfWord(false) {
    for (int i = 0; i < 26; ++i) {
        children[i] = nullptr;
    }
}

Trie::Trie() : root(new TrieNode()) {}

Trie::~Trie() {
    destroy(root);
}

void Trie::collect(const TrieNode* node, string& word,
                   vector<string>& out, size_t limit) {
    if (!node || out.size() >= limit) return;

    if (node->isEndOfWord) {
        out.push_back(word);
    }

    for (int i = 0; i < 26 && out.size() < limit; ++i) {
        if (node->children[i]) {
            word.push_back(static_cast<char>('a' + i));
            collect(node->children[i], word, out, limit);
            word.pop_back();
        }
    }
}

void Trie::destroy(TrieNode* node) {
    if (!node) return;

    for (int i = 0; i < 26; ++i) {
        destroy(node->children[i]);
    }

    delete node;
}

void Trie::insertWord(const string& word) {
    if (word.empty()) return;

    TrieNode* current = root;

    for (char ch : word) {
        if (ch < 'a' || ch > 'z') return;

        int index = ch - 'a';

        if (!current->children[index]) {
            current->children[index] = new TrieNode();
        }

        current = current->children[index];
    }

    current->isEndOfWord = true;
}

bool Trie::search(const string& word) const {
    if (word.empty()) return false;

    const TrieNode* current = root;

    for (char ch : word) {
        if (ch < 'a' || ch > 'z') return false;

        int index = ch - 'a';

        if (!current->children[index]) return false;

        current = current->children[index];
    }

    return current->isEndOfWord;
}

vector<string> Trie::wordsWithPrefix(const string& prefix, size_t limit) const {
    vector<string> result;

    if (prefix.empty() || limit == 0) return result;

    const TrieNode* current = root;

    for (char ch : prefix) {
        if (ch < 'a' || ch > 'z') return result;

        int index = ch - 'a';

        if (!current->children[index]) return result;

        current = current->children[index];
    }

    string word = prefix;
    collect(current, word, result, limit);

    return result;
}
