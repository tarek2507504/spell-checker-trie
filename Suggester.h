#pragma once

#include <string>
#include <vector>
#include "Dictionary.h"
#include "SpellChecker.h"
using namespace std;

class Suggester {
private:
    const Dictionary& dictionary;

    static string clean(const string& input);
    void printSuggestions(const string& word) const;

public:
    explicit Suggester(const Dictionary& dict);

    static int editDistance(const string& a, const string& b);
    vector<string> suggestCorrections(const string& word,
                                      size_t maxCount = 5) const;
    vector<string> autoComplete(const string& prefix,
                                size_t limit = 10) const;
    void checkAndSuggestFromUser(const SpellChecker& checker) const;
    void suggestFromUser(const SpellChecker& checker) const;
    void autoCompleteFromUser() const;
};
