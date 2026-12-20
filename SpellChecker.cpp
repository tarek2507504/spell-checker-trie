#include "SpellChecker.h"

#include <algorithm>
#include <cctype>
#include <iostream>

size_t SpellCheckResult::correctCount() const {
    size_t count = 0;

    for (const WordCheck& w : words) {
        if (w.isCorrect) ++count;
    }

    return count;
}

size_t SpellCheckResult::incorrectCount() const {
    return words.size() - correctCount();
}

vector<string> SpellCheckResult::uniqueIncorrectWords() const {
    vector<string> unique;
    set<string> seen;

    for (const WordCheck& w : words) {
        if (!w.isCorrect && seen.insert(w.normalized).second) {
            unique.push_back(w.normalized);
        }
    }

    return unique;
}

SpellChecker::SpellChecker(const Dictionary& dict) : dictionary(dict) {}

string SpellChecker::toLower(const string& input) {
    string result = input;

    transform(result.begin(), result.end(), result.begin(),
        [](unsigned char ch) {
            return static_cast<char>(tolower(ch));
        });

    return result;
}

const set<string>& SpellChecker::commonContractions() {
    static const set<string> contractions = {
        "i'm", "i've", "i'll", "i'd",
        "you're", "you've", "you'll", "you'd",
        "he's", "he'll", "he'd", "she's", "she'll", "she'd",
        "it's", "it'll", "it'd",
        "we're", "we've", "we'll", "we'd",
        "they're", "they've", "they'll", "they'd",
        "that's", "there's", "here's", "what's", "who's", "where's",
        "how's", "when's", "why's", "let's",
        "can't", "won't", "don't", "doesn't", "didn't", "isn't",
        "aren't", "wasn't", "weren't", "hasn't", "haven't", "hadn't",
        "wouldn't", "couldn't", "shouldn't", "mustn't", "needn't",
        "ain't", "y'all", "o'clock"
    };

    return contractions;
}

vector<string> SpellChecker::splitIntoWords(const string& text,
                                             size_t& ignored) {
    vector<string> tokens;
    string current;

    auto finishToken = [&]() {
        while (!current.empty() && current.front() == '\'') {
            current.erase(0, 1);
        }

        while (!current.empty() && current.back() == '\'') {
            current.pop_back();
        }

        if (!current.empty()) {
            const bool hasDigit = any_of(current.begin(), current.end(),
                [](unsigned char ch) {
                    return isdigit(ch) != 0;
                });

            if (hasDigit) {
                ++ignored;
            } else {
                tokens.push_back(current);
            }
        }

        current.clear();
    };

    for (unsigned char ch : text) {
        if (isalnum(ch) || ch == '\'') {
            current += static_cast<char>(ch);
        } else {
            finishToken();
        }
    }

    finishToken();
    return tokens;
}

vector<string> SpellChecker::splitIntoWords(const string& text) {
    size_t ignored = 0;
    return splitIntoWords(text, ignored);
}

bool SpellChecker::isWordCorrect(const string& word) const {
    const string lower = toLower(word);

    if (lower.find('\'') == string::npos) {
        return dictionary.isWordPresent(lower);
    }

    if (commonContractions().count(lower) > 0) {
        return true;
    }

    const size_t length = lower.size();

    if (length > 2 && lower.compare(length - 2, 2, "'s") == 0) {
        const string stem = lower.substr(0, length - 2);

        return stem.find('\'') == string::npos &&
               dictionary.isWordPresent(stem);
    }

    return false;
}

SpellCheckResult SpellChecker::checkText(const string& text) const {
    SpellCheckResult result;
    const vector<string> tokens =
        splitIntoWords(text, result.ignoredCount);

    size_t position = 0;

    for (const string& token : tokens) {
        WordCheck check;
        check.original = token;
        check.normalized = toLower(token);
        check.position = ++position;
        check.isCorrect = isWordCorrect(check.normalized);
        result.words.push_back(check);
    }

    return result;
}

void SpellChecker::displayResult(const SpellCheckResult& result) {
    cout << "\n===== SPELL CHECK RESULT =====\n";

    if (result.words.empty()) {
        cout << "No words found to check.\n";

        if (result.ignoredCount > 0) {
            cout << "Ignored (contain digits): " << result.ignoredCount << '\n';
        }

        return;
    }

    cout << "Correct words:\n";

    if (result.correctCount() == 0) {
        cout << "  (none)\n";
    } else {
        cout << "  ";
        bool first = true;

        for (const WordCheck& w : result.words) {
            if (!w.isCorrect) continue;

            if (!first) cout << ", ";
            cout << w.original;
            first = false;
        }

        cout << '\n';
    }

    cout << "\nIncorrect words:\n";

    if (result.incorrectCount() == 0) {
        cout << "  (none) - no spelling mistakes found!\n";
    } else {
        for (const WordCheck& w : result.words) {
            if (w.isCorrect) continue;

            cout << "  " << w.original << "   (word #" << w.position << ")\n";
        }
    }

    cout << "\n------------------------------\n";
    cout << "Words checked: " << result.words.size() << '\n';
    cout << "Correct:       " << result.correctCount() << '\n';
    cout << "Incorrect:     " << result.incorrectCount() << '\n';

    if (result.ignoredCount > 0) {
        cout << "Ignored (contain digits): " << result.ignoredCount << '\n';
    }

    cout << "==============================\n";
}

void SpellChecker::checkFromUser() const {
    cout << "Enter a word or a sentence to check: ";

    string line;

    if (!getline(cin, line)) {
        cout << "\nNo input received.\n";
        return;
    }

    displayResult(checkText(line));
}
