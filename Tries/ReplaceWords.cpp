/*
Problem: 648. Replace Words
Topic: Trie (Prefix Tree), String, Hash Map
Difficulty: Medium

Approach:
- Construct a Trie using all dictionary roots.
- Insert each root character by character.
- Mark the last node of every root as endOfWord.
- Traverse each sentence word through the Trie.
- Return immediately when the first endOfWord node is found,
  ensuring the shortest matching root is selected.
- If no root matches, retain the original word.
- Reconstruct the sentence with spaces between words.

Complexity:
- Time: O(D + S) average
  D = Total characters in dictionary.
  S = Total characters in sentence.
- Space: O(D) for the Trie.

Key Insight:
A Trie allows efficient prefix matching. Returning as soon as
endOfWord is encountered guarantees the shortest valid root.
*/
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <sstream>

using namespace std;
class Node
{
public:
    unordered_map<char, Node *> children;
    bool endofWord;
    Node() { endofWord = false; }
    ~Node()
    {
        for (auto &child : children)
        {
            delete child.second;
        }
    }
};
class Trie
{
    Node *root;

public:
    Trie() { root = new Node(); }
    ~Trie() { delete root; }

    void insert(string word)
    {
        Node *temp = root;
        for (int i = 0; i < word.size(); i++)
        {
            if (temp->children.count(word[i]) == 0)
            {
                temp->children[word[i]] = new Node();
            }
            temp = temp->children[word[i]];
        }
        temp->endofWord = true;
    }

    string search(string word)
    {
        Node *temp = root;
        string dummy = "";

        for (int i = 0; i < word.size(); i++)
        {
            if (temp->children.count(word[i]))
            {
                dummy += word[i];
                temp = temp->children[word[i]];
                if (temp->endofWord)
                {
                    return dummy;
                }
            }
            else
            {
                return word;
            }
        }
        return word;
    }
};

class Solution
{
public:
    string replaceWords(vector<string> &dictionary, string sentence)
    {
        Trie root;
        for (int i = 0; i < dictionary.size(); i++)
        {
            root.insert(dictionary[i]);
        }
        stringstream ss(sentence);
        string word;
        string ans = "";
        bool first = true;
        while (ss >> word)
        {
            if (!first)
            {
                ans += " ";
            }
            ans += root.search(word);
            first = false;
        }
        return ans;
    }
};