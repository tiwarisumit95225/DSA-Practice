/*
Problem: 677. Map Sum Pairs
Topic: Trie (Prefix Tree), Hash Map
Difficulty: Medium

Approach:
- Construct a Trie where every node stores a cumulative prefix sum.
- Use an unordered_map to maintain the previous value of each key.
- Calculate delta = new value - old value during insertion.
- Update cumulative sums along the key's Trie path using delta.
- For sum(prefix), traverse to the prefix node and return its value.

Time Complexity:
- insert(): O(L) average
- sum(): O(P) average

Space Complexity:
- O(T + K)
  T = Number of Trie nodes.
  K = Number of distinct keys.

Key Insight:
Store cumulative sums at Trie nodes instead of calculating
the sum of every matching key during each query.
Use delta updates to handle duplicate key insertions correctly.
*/

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
using namespace std;

class Node
{
public:
    unordered_map<char, Node *> children;
    int value;
    Node() { value = 0; }
};

class MapSum
{
    Node *root;
    unordered_map<string, int> mp;

public:
    MapSum() { root = new Node(); }

    void insert(string key, int val)
    {
        int delta = val - mp[key];
        mp[key] = val;
        Node *temp = root;
        for (int i = 0; i < key.size(); i++)
        {
            if (temp->children.count(key[i]) == 0)
            {
                temp->children[key[i]] = new Node();
            }
            temp = temp->children[key[i]];
            temp->value += delta;
        }
    }

    int sum(string prefix)
    {
        Node *temp = root;

        for (int i = 0; i < prefix.size(); i++)
        {
            if (temp->children.count(prefix[i]) == 0)
            {
                return 0;
            }
            temp = temp->children[prefix[i]];
        }
        return temp->value;
    }
};
