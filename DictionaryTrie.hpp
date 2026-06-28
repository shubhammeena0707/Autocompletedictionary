
#ifndef DICTIONARY_TRIE_HPP
#define DICTIONARY_TRIE_HPP

#include <vector>
#include <string>

using namespace std;

class MTNode;     // forward declaration
class LinkedListNode;  // forward declaration

//The class for a dictionary ADT, implemented as a trie

class DictionaryTrie
{
private:
    int count;    // number of key in Mway tree
    MTNode *root; // root of MTNode

    /** helper method to recursive delete the MTNode */
    void deleteAll(MTNode *n);

    /** helper method to check if the order of topN word change while
     * inserting the new node into the LinkedList */
    bool topNChange(LinkedListNode *head, MTNode *newNode, int n);

    /** helper method to find the keyNode start from the every node in the input vector and set the
     *  string stored inside the keyNode into the returned string vector */
    vector<string> findString(const vector<MTNode *> &sorted);

    /** helper method to recursive delete the linkedlist node in the sorted linkedlist */
    void recursiveDeleteLinkedListNode(LinkedListNode *n);

public:
    DictionaryTrie(); /* Constructor */

    /* Insert a word with its frequency into the dictionary.
     * Return true if the word was inserted, and false if it was not (i.e. it was already in the dictionary
     * or it was invalid (empty string) */
    bool insert(string word, unsigned int freq);

    /* Return true if word is in the dictionary, and false otherwise */
    bool find(string word) const;

    /* Return up to num_completions of the most frequent completions of the prefix, such that the
     * completions are words in the dictionary. If there are fewer than num_completions legal completions,
     * this function returns a vector with as many completions as possible.*/
    vector<string> predictCompletions(string prefix, unsigned int num_completions);

    /* Destructor */
    ~DictionaryTrie();
};

/** A class, instances of which are nodes in an Multi-way Tree.                 
*/
class MTNode
{
private:
    unsigned int freq;     // the frequency of the word
    vector<MTNode *> arr;  // the array of pointers to other MTNodes
    bool isKey;            // check if the current node is a key
    MTNode *parent;        // pointer to the parent
    unsigned int maxCount; // the max freq of subtree
    unsigned int numMax;   // the number of node with max count
    bool isVisited;        // check if the MTNode is visited
    string str;            // to store the string of current node

    /*  constructor to create a new MTNode  */
    MTNode(int freq);

    /* copy constructor */
    MTNode(MTNode *copy);

    friend class DictionaryTrie; // allow DictionaryTrie method access its private member
};

/** A 'function class' for use as the LinkedList node for sorted LinkedList.
*/
class LinkedListNode
{
private:
    LinkedListNode *next;        // pointer to next linkedlist node
    MTNode *data;                // the data stored inside linkedlist node
    friend class DictionaryTrie; // allow DictionaryTrie method access its private member
public:
    /** Constructor for a new LinkedList Node with the data as MTNode and
     * insert the new Node between the prev node and next node.
     */
    LinkedListNode(MTNode *data, LinkedListNode *prev, LinkedListNode *next);
};

#endif // DICTIONARY_TRIE_HPP