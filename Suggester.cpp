#include "Suggester.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <tuple>
using namespace std;

Suggester::Suggester(const Dictionary& dict) : dictionary(dict) {}

string Suggester::clean(const string& input) {
    string result;
    for (unsigned char c : input) {
        unsigned char lower = static_cast<unsigned char>(tolower(c));
        if (lower >= 'a' && lower <= 'z') result.push_back(static_cast<char>(lower));
    }
    return result;
}

int Suggester::editDistance(const string& a, const string& b) {
    const size_t n = a.size(), m = b.size();
    vector<vector<int>> d(n + 1, vector<int>(m + 1));
    for (size_t i = 0; i <= n; ++i) d[i][0] = static_cast<int>(i);
    for (size_t j = 0; j <= m; ++j) d[0][j] = static_cast<int>(j);

    for (size_t i = 1; i <= n; ++i) {
        for (size_t j = 1; j <= m; ++j) {
            d[i][j] = min({d[i-1][j] + 1, d[i][j-1] + 1,
                d[i-1][j-1] + (a[i-1] != b[j-1])});
            if (i > 1 && j > 1 && a[i-1] == b[j-2] && a[i-2] == b[j-1])
                d[i][j] = min(d[i][j], d[i-2][j-2] + 1);
        }
    }
    return d[n][m];
}

vector<string> Suggester::suggestCorrections(
    const string& input, size_t maxCount) const {
    const string word = clean(input);
    if (word.empty() || maxCount == 0) return {};
    const int maxDist = word.size() <= 4 ? 1 : 2;
    vector<tuple<int, int, string>> found;

    for (const string& candidate : dictionary.getAllWords()) {
        if (abs(static_cast<int>(candidate.size()) -
                     static_cast<int>(word.size())) > maxDist) continue;
        const int dist = editDistance(word, candidate);
        if (dist == 0 || dist > maxDist) continue;

        size_t common = 0;
        while (common < word.size() && common < candidate.size() &&
               word[common] == candidate[common]) ++common;
        found.emplace_back(dist, -static_cast<int>(common), candidate);
    }
    sort(found.begin(), found.end());

    vector<string> result;
    for (size_t i = 0; i < found.size() && i < maxCount; ++i)
        result.push_back(get<2>(found[i]));
    return result;
}

vector<string> Suggester::autoComplete(
    const string& prefix, size_t limit) const {
    const string p = clean(prefix);
    if (p.empty()) return {};
    return dictionary.getWordsWithPrefix(p, limit);
}

void Suggester::printSuggestions(const string& word) const {
    const auto suggestions = suggestCorrections(word);
    cout << "  " << word << " -> ";
    if (suggestions.empty()) cout << "(no suggestions)";
    for (size_t i = 0; i < suggestions.size(); ++i)
        cout << (i ? ", " : "") << suggestions[i];
    cout << '\n';
}

void Suggester::checkAndSuggestFromUser(const SpellChecker& checker) const {
    cout << "Enter a word or sentence: ";
    string line;
    if (!getline(cin, line)) return;
    SpellCheckResult result = checker.checkText(line);
    SpellChecker::displayResult(result);
    const auto wrong = result.uniqueIncorrectWords();
    if (!wrong.empty()) {
        cout << "\n===== SUGGESTIONS =====\n";
        for (const auto& word : wrong) printSuggestions(word);
    }
}

void Suggester::suggestFromUser(const SpellChecker& checker) const {
    cout << "Enter a word: ";
    string word;
    if (!(cin >> word)) return;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (clean(word).empty()) cout << "Invalid input.\n";
    else if (checker.isWordCorrect(word)) cout << word << " is correct.\n";
    else {
        cout << "Suggestions:\n";
        printSuggestions(word);
    }
}

void Suggester::autoCompleteFromUser() const {
    cout << "Enter a prefix: ";
    string prefix;
    if (!(cin >> prefix)) return;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    const auto matches = autoComplete(prefix);
    if (matches.empty()) cout << "No matching words.\n";
    else for (const auto& word : matches) cout << word << '\n';
}
