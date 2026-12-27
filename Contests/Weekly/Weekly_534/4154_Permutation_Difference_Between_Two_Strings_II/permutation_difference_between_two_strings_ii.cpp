/*
    ==============
    === MEDIUM ===
    ==============

    ===================================================
    4154) Permutation Difference Between Two Strings II
    ===================================================

    ============
    Description:
    ============

    You are given two strings s and t of the same length, consisting of
    lowercase English letters, where t is an anagram of s.

    A pairing is valid if every index i of s is paired with exactly one index j
    of t such that s[i] == t[j], and every index of t is used exactly once.

    The permutation difference of a pairing is the sum of |i - j| over all
    pairs (i, j), where |i - j| denotes the absolute difference between i and
    j.

    Return the minimum possible permutation difference among all valid
    pairings.

    ==================================================================
    FUNCTION: long long findPermutationDifference(string s, string t);
    ==================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: s = "abc", t = "bac"
    Output: 2

    --- Example 2 ---
    Input: s = "aab", t = "aba"
    Output: 2

    --- Example 3 ---
    Input: s = "abba", t = "baab"
    Output: 4


    *** Constraints ***
    1 <= s.length == t.length <= 5 * 10^5
    s and t consist of lowercase English letters.
    t is an anagram of s.

*/

#include <queue>
#include <string>
#include <unordered_map>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 25.58% */
/* Space Beats: 95.73% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
public:
    long long findPermutationDifference(string s, string t)
    {
        const int N = t.size();
        long long result = 0LL;

        unordered_map<int,queue<int>> umap_t;
        for (int i = 0; i < N; i++)
        {
            char chr = t[i];
            
            umap_t[chr].push(i);
        }

        for (int i = 0; i < N; i++)
        {
            char chr = s[i];
            
            int closest_idx_in_t = umap_t[chr].front();
            umap_t[chr].pop();

            int& j = closest_idx_in_t;

            result += 1LL * abs(i - j);
        }
        
        return result;
    }
};
