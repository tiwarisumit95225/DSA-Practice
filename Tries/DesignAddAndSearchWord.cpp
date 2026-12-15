
/*
Problem: Design Add and Search Words Data Structure
LeetCode: 211
Topic: Trie, DFS, Backtracking
Difficulty: Medium

Approach:
- Implemented a Trie using unordered_map<char, Node*>.
- Used addWord() to insert words into the Trie.
- Used recursive DFS to search for words.
- For normal characters, followed the corresponding child node.
- For '.', explored all available children recursively.
- Returned true if any path matched the complete word
  and reached an end-of-word node.

Time Complexity:
- addWord(): O(L) average
- search(): O(K^L) worst case

Space Complexity:
- Trie: O(N)
- Recursive stack: O(L)

Key Insight:
Wildcard searching requires DFS and backtracking
because '.' can represent any character.
*/

#include <iostream>
#include <unordered_map>
using namespace std;
class Node {
public:
    unordered_map<char, Node*> children;
    bool endofword;
    Node() { endofword = false; }
    ~Node() {
        for (auto& child : children) {
            delete child.second;
        }
    }
};

class WordDictionary {
    Node* root;

public:
    WordDictionary() { root = new Node(); }
    ~WordDictionary() { delete root; }

    void addWord(string word) {
        Node* temp = root;
        for (int i = 0; i < word.size(); i++) {
            if (temp->children.count(word[i]) == 0) {
                temp->children[word[i]] = new Node();
            }
            temp = temp->children[word[i]];
        }
        temp->endofword = true;
    }

    bool wildcard(Node* temp, string& word, int index) {
        if (index == word.size()) {
            return temp->endofword;
        }
        if (word[index] != '.') {
            if (temp->children.count(word[index]) == 0) {
                return false;
            }
            return wildcard(temp->children[word[index]] , word, index + 1);
        } else {
            for (auto& child : temp->children) {
                if (wildcard(child.second, word, index + 1))
                    return true;
            }
            return false;
        }
    }

    bool search(string word) {
        Node* temp = root;

        return wildcard(temp, word, 0);
    }
};
