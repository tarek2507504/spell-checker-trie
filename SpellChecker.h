#pragma once

#include <cstddef>
#include <set>
#include <string>
#include <vector>
#include "Dictionary.h"
using namespace std;

struct WordCheck {
    string original;
    string normalized;
    size_t position;
    bool isCorrect;
};

struct SpellCheckResult {
    vector<WordCheck> words;
    size_t ignoredCount = 0;

    size_t correctCount() const;
    size_t incorrectCount() const;
    vector<string> uniqueIncorrectWords() const;
};

class SpellChecker {
private:
    const Dictionary& dictionary;

    static string toLower(const string& input);
    static const set<string>& commonContractions();

public:
    explicit SpellChecker(const Dictionary& dict);

    static vector<string> splitIntoWords(const string& text, size_t& ignored);
    static vector<string> splitIntoWords(const string& text);

    bool isWordCorrect(const string& word) const;
    SpellCheckResult checkText(const string& text) const;
    static void displayResult(const SpellCheckResult& result);
    void checkFromUser() const;
};
