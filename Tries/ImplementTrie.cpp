
/*
Problem: Implement Trie (Prefix Tree)
LeetCode: 208
Topic: Trie (Prefix Tree)
Difficulty: Medium

Approach:
- Implemented Trie using unordered_map<char, Node*>.
- Each node stores child nodes and an end-of-word flag.
- insert(): Creates nodes character by character and marks
  the final node as the end of a word.
- search(): Traverses the Trie and checks whether the
  complete word exists.
- startsWith(): Checks whether the given prefix exists
  in the Trie without requiring an end-of-word marker.

Time Complexity:
- insert(): O(L)
- search(): O(L)
- startsWith(): O(L)

Space Complexity:
- O(N), where N is the total number of Trie nodes.

Key Insight:
A Trie stores words character by character and allows
efficient word lookup and prefix-based searching.
*/
#include <iostream>
#include <unordered_map>
using namespace std;
class Node {
public:
    unordered_map<char, Node*> children;
    bool endofWord;
    Node() { endofWord = false; }
    ~Node() {
        for (auto& child : children) {
            delete child.second;
        }
    }
};
class Trie {
    Node* root;

public:
    Trie() { root = new Node(); }
    ~Trie() { delete root; }

    void insert(string word) {
        Node* temp = root;
        for (int i = 0; i < word.size(); i++) {
            if (temp->children.count(word[i]) == 0) {
                temp->children[word[i]] = new Node();
            }
            temp = temp->children[word[i]];
        }
        temp->endofWord = true;
    }

    bool search(string word) {
        Node* temp = root;
        for (int i = 0; i < word.size(); i++) {
            if (temp->children.count(word[i])) {
                temp = temp->children[word[i]];
            } else {
                return false;
            }
        }
        return temp->endofWord;
    }

    bool startsWith(string prefix) {
        Node* temp = root;

        for (int i = 0; i < prefix.size(); i++) {
            if (temp->children.count(prefix[i]) == 0) {
                return false;
            }
            temp = temp->children[prefix[i]];
        }

        return true;
    }
};