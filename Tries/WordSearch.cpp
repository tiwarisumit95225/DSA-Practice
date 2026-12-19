/*
Problem: 212. Word Search II
Topic: Trie (Prefix Tree), DFS, Backtracking
Difficulty: Hard

Approach:
- Build a Trie containing all the given words.
- Start DFS from every cell of the board.
- Traverse the Trie according to the characters in adjacent cells.
- Explore all four directions: up, down, left, and right.
- Mark the current cell as visited to avoid reusing it in the same path.
- Restore the cell after exploring all possible directions.
- When a Trie node marks the end of a word, add that word to the result.
- Set endofWord to false after finding a word to avoid duplicates.
- Use Trie pruning to stop exploring paths that cannot form any word.

Time Complexity:
- Trie construction: O(W * L)
- Board DFS: O(M * N * 4^L) worst case
  W = Number of words
  L = Maximum word length
  M = Number of board rows
  N = Number of board columns

Space Complexity:
- O(W * L) for the Trie.
- O(L) auxiliary recursion space, excluding the Trie.

Key Insight:
Combining Trie with DFS and backtracking allows us to
search for multiple words simultaneously.
Trie prefix matching avoids exploring paths that cannot
form any word in the dictionary.
*/

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

class Node
{
public:
    unordered_map<char, Node *> children;
    bool endofWord;
    string word;
    Node()
    {
        endofWord = false;
        word = "";
    }
};

class Trie
{
    Node *root;

public:
    Trie() { root = new Node(); }
    Node *getRoot() { return root; }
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
        temp->word = word;
    }
};

class Solution
{
public:
    void dfs(vector<vector<char>> &board, int row, int col, Node *temp,
             vector<string> &result)
    {
        if (row < 0 || row >= board.size() || col < 0 ||
            col >= board[0].size() || board[row][col] == '#')
        {
            return;
        }

        if (temp->children.count(board[row][col]))
        {
            Node *next = temp->children[board[row][col]];
            if (next->endofWord)
            {
                result.push_back(next->word);
                next->endofWord = false;
            }
            char ch = board[row][col];
            board[row][col] = '#';
            dfs(board, row - 1, col, next, result);
            dfs(board, row + 1, col, next, result);
            dfs(board, row, col - 1, next, result);
            dfs(board, row, col + 1, next, result);
            board[row][col] = ch;
        }
    }
    vector<string> findWords(vector<vector<char>> &board,
                             vector<string> &words)
    {
        if (board.empty() || board[0].empty() || words.empty())
            return {};

        Trie arr;
        vector<string> result;
        for (auto &ch : words)
        {
            arr.insert(ch);
        }
        Node *temp = arr.getRoot();
        for (int i = 0; i < board.size(); i++)
        {
            for (int j = 0; j < board[0].size(); j++)
            {
                dfs(board, i, j, temp, result);
            }
        }
        return result;
    }
};