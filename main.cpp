#include "DictionaryTrie.hpp"
#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

void printCompletions(const vector<string>& completions) {
    if (completions.empty()) {
        cout << "No completions found." << endl;
        return;
    }
    
    cout << "Completions: ";
    for (const auto& word : completions) {
        cout << word << " ";
    }
    cout << endl;
}

int main()
{
    DictionaryTrie dict;

    // Insert some words with frequencies
    cout << "Inserting words into the dictionary..." << endl;
    cout << "**************************************" << endl;

    ifstream file("dictionary.txt");
    string word;
    int freq;

    if (!file)
    {
        cout << "Testing the Hard coded data" << endl;
        dict.insert("apple", 10);
        dict.insert("appetizer", 5);
        dict.insert("application", 8);
        dict.insert("banana", 7);
        dict.insert("band", 3);
        dict.insert("bandana", 2);
        dict.insert("app", 12);
        dict.insert("app store", 4);

        // Test find function
        cout << "\nTesting find function:" << endl;
        cout << "Find 'apple': " << (dict.find("apple") ? "Found" : "Not found") << endl;
        cout << "Find 'app': " << (dict.find("app") ? "Found" : "Not found") << endl;
        cout << "Find 'orange': " << (dict.find("orange") ? "Found" : "Not found") << endl;

        // Test predictCompletions
        cout << "\nTesting predictCompletions:" << endl;

        cout << "\nCompletions for 'app':" << endl;
        vector<string> completions = dict.predictCompletions("app", 3);
        printCompletions(completions);

        cout << "\nCompletions for 'app' (top 5):" << endl;
        completions = dict.predictCompletions("app", 5);
        printCompletions(completions);

        cout << "\nCompletions for 'ban':" << endl;
        completions = dict.predictCompletions("ban", 2);
        printCompletions(completions);

        cout << "\nCompletions for 'xyz' (non-existent prefix):" << endl;
        completions = dict.predictCompletions("xyz", 3);
        printCompletions(completions);

        // Test with space in word
        cout << "\nCompletions for 'app s':" << endl;
        completions = dict.predictCompletions("app s", 2);
        printCompletions(completions);

        return 0;
    }

    while (file >> word >> freq)
    {
        dict.insert(word, freq);
    }

    file.close();

    int choice;
    cout << "Enter a number (0-2): " << endl;
    cout << "0 to exit , 1 to find if word exist in dictionry , 2 to autocomplete word" << endl;
    cin >> choice;
    string wor;
    int num;
    vector<string> completions;

    while(choice != 0){
        if(choice == 1){
            cout << "\nTesting find function:" << endl;
            cout << "Give the word" << endl;
            cin >> wor;
            cout << "Find : " << (dict.find(wor) ? "Found" : "Not found") << endl<<endl;
        }
        else if(choice == 2){
            cout << "Enter word and no of completions" << endl;
            cin >> wor >> num;
            cout << "\nCompletions for " << wor << ": " << endl;
            completions = dict.predictCompletions(wor, num);
            printCompletions(completions);
            cout<<endl;
        }
        else{
            cout << "Invalid choice\n";
            cout<<endl<<endl;
        }
        cout << "0 to exit , 1 to find if word exist in dictionry , 2 to autocomplete word" << endl;
        cin >> choice;
    }
        cout << "Exiting" << endl;
    return 0;
}