#include "Dictionary.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>

string Dictionary::normalize(const string& input) {
    string result = input;

    transform(result.begin(), result.end(), result.begin(),
        [](unsigned char c) {
            return static_cast<char>(tolower(c));
        });

    return result;
}

bool Dictionary::valid(const string& word) {
    if (word.empty()) return false;

    for (unsigned char c : word) {
        if (c < 'a' || c > 'z') return false;
    }

    return true;
}

bool Dictionary::loadDictionary(const string& filename) {
    ifstream file(filename);

    if (!file) {
        cerr << "Error: cannot open " << filename << '\n';
        return false;
    }

    string word;
    size_t added = 0;
    size_t skipped = 0;

    while (file >> word) {
        word = normalize(word);

        if (!valid(word)) {
            ++skipped;
            continue;
        }

        if (words.insert(word).second) {
            trie.insertWord(word);
            ++added;
        }
    }

    if (file.bad()) {
        cerr << "Error while reading dictionary.\n";
        return false;
    }

    cout << "Dictionary loaded. New words: " << added
         << " | Total unique words: " << words.size() << '\n';

    if (skipped) {
        cout << "Invalid entries skipped: " << skipped << '\n';
    }

    return true;
}

bool Dictionary::addWord(const string& input, const string& filename) {
    string word = normalize(input);

    if (!valid(word)) {
        cout << "Invalid word: use English letters a-z only.\n";
        return false;
    }

    if (words.count(word)) {
        cout << "Word already exists.\n";
        return false;
    }

    ofstream file(filename, ios::app);

    if (!file) {
        cerr << "Cannot open dictionary file for writing.\n";
        return false;
    }

    file << word << '\n';

    if (!file) {
        cerr << "Failed to save word.\n";
        return false;
    }

    file.close();
    words.insert(word);
    trie.insertWord(word);

    cout << "Word added successfully.\n";
    return true;
}

bool Dictionary::isWordPresent(const string& input) const {
    string word = normalize(input);
    return valid(word) && trie.search(word);
}

void Dictionary::displayWords() const {
    if (words.empty()) {
        cout << "Dictionary is empty.\n";
        return;
    }

    cout << "\n===== DICTIONARY =====\n";

    for (const auto& word : words) {
        cout << word << '\n';
    }

    cout << "Total words: " << words.size() << '\n';
}

size_t Dictionary::getWordCount() const {
    return words.size();
}

vector<string> Dictionary::getAllWords() const {
    return vector<string>(words.begin(), words.end());
}

vector<string> Dictionary::getWordsWithPrefix(const string& input,
                                               size_t limit) const {
    string prefix = normalize(input);

    if (!valid(prefix)) return {};

    return trie.wordsWithPrefix(prefix, limit);
}
