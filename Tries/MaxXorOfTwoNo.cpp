/*
Problem: 421. Maximum XOR of Two Numbers in an Array
Topic: Trie (Bitwise Trie), Greedy, Bit Manipulation
Difficulty: Medium

Approach:
- Build a Bitwise Trie to store the binary representation of each number.
- Store each number using 32 bits, from bit 31 to bit 0.
- For every number, traverse the Trie to find the maximum XOR partner.
- At each bit position, prefer the opposite bit (0 for 1, or 1 for 0)
  to maximize the XOR result.
- If the opposite bit is unavailable, follow the same-bit branch.
- Maintain the maximum XOR across all numbers.

Time Complexity:
- O(32 * N), where N is the number of elements.
- Trie insertion and XOR query each take O(32).

Space Complexity:
- O(32 * N) in the worst case.

Key Insight:
To maximize XOR, greedily prefer the opposite bit at every
position, starting from the most significant bit.
A Bitwise Trie allows efficient searching without checking
every possible pair.
*/

#include <iostream>
#include <vector>
using namespace std;

class Node
{
public:
    Node *child[2] = {nullptr, nullptr};
};
class Trie
{
    Node *root;

public:
    Trie() { root = new Node(); }
    void insert(int n)
    {
        Node *temp = root;

        for (int i = 31; i >= 0; i--)
        {
            int bit = (n >> i) & 1;
            if (temp->child[bit] == nullptr)
            {
                temp->child[bit] = new Node();
            }
            temp = temp->child[bit];
        }
    }

    int getMaxXOR(int n)
    {
        Node *temp = root;
        int ans = 0;
        for (int i = 31; i >= 0; i--)
        {
            int bit = (n >> i) & 1;
            int opposite = 1 - bit;
            if (temp->child[opposite])
            {
                temp = temp->child[opposite];
                ans |= (1 << i);
            }
            else
            {
                temp = temp->child[bit];
            }
        }
        return ans;
    }
};

class Solution
{
public:
    int findMaximumXOR(vector<int> &nums)
    {
        Trie num;
        for (auto &no : nums)
        {
            num.insert(no);
        }
        int maxxor = 0;
        for (auto &no : nums)
        {
            maxxor = max(maxxor, num.getMaxXOR(no));
        }
        return maxxor;
    }
};