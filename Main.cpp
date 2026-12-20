#include <iostream>
#include <limits>
#include <string>
#include "Dictionary.h"
#include "SpellChecker.h"
#include "Suggester.h"
using namespace std;
int main() {
    const string dictionaryFile = "dictionary.txt";
    Dictionary dictionary;

    if (!dictionary.loadDictionary(dictionaryFile)) {
        cerr << "Could not load dictionary. Check Working Directory.\n";
        return 1;
    }

    SpellChecker spellChecker(dictionary);
    Suggester suggester(dictionary);
    int choice = 0;

    do {
        cout << "\n========== SPELL CHECKER ==========\n"
            << "1. Add a dictionary word" << endl;
                  << "2. Search for a word" << endl;
                  << "3. Display dictionary words" << endl;
                  << "4. Show dictionary word count" << endl;
                  << "5. Check a sentence and show suggestions" << endl;
                  << "6. Suggest corrections for one word" << endl;
                  << "7. Auto-complete a prefix" << endl;
                  << "8. Exit" << endl;
                  << "Choose an option: ";

        if (!(std::cin >> choice)) {
            cout << "Please enter a number from 1 to 8." << endl;
            cin.clear();
            cin.ignore(numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits< streamsize>::max(), '\n');

        switch (choice) {
        case 1: {
            string word;
            cout << "Enter a new word: ";
            cin >> word;
            cin.ignore(numeric_limits< streamsize>::max(), '\n');
            dictionary.addWord(word, dictionaryFile);
            break;
        }
        case 2: {
            string word;
            cout << "Enter a word to search: ";
            cin >> word;
            cin.ignore(numeric_limits< streamsize>::max(), '\n');
            cout << (dictionary.isWordPresent(word) ?
                "Word exists in dictionary.\n" : "Word not found.\n");
            break;
        }
        case 3: dictionary.displayWords(); break;
        case 4: cout << "Total words: " << dictionary.getWordCount() << '\n'; break;
        case 5: suggester.checkAndSuggestFromUser(spellChecker); break;
        case 6: suggester.suggestFromUser(spellChecker); break;
        case 7: suggester.autoCompleteFromUser(); break;
        case 8: cout << "Thank you for using Spell Checker!\n"; break;
        default:cout << "Invalid choice. Select 1-8.\n";
        }
    } while (choice != 8);
    return 0;
}
