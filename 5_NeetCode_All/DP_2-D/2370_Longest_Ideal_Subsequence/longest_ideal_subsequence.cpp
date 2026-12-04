/*
    ==============
    === MEDIUM ===
    ==============

    ===============================
    2370) Longest Ideal Subsequence
    ===============================

    ============
    Description:
    ============

    You are given a string s consisting of lowercase letters and an integer k.
    We call a string t ideal if the following conditions are satisfied:

        + t is a subsequence of the string s.

        + The absolute difference in the alphabet order of every two adjacent
          letters in t is less than or equal to k.

    Return the length of the longest ideal string.

    A subsequence is a string that can be derived from another string by
    deleting some or no characters without changing the order of the remaining
    characters.

    Note that the alphabet order is not cyclic. For example, the absolute
    difference in the alphabet order of 'a' and 'z' is 25, not 1.

    ==================================================
    FUNCTION: int longestIdealString(string s, int k);
    ==================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: s = "acfgbd", k = 2
    Output: 4
    Explanation: The longest ideal string is "acbd". The length of this string
                 is 4, so 4 is returned.  Note that "acfgbd" is not ideal
                 because 'c' and 'f' have a difference of 3 in alphabet order.


    --- Example 2 ---
    Input: s = "abcd", k = 3
    Output: 4
    Explanation: The longest ideal string is "abcd". The length of this string
                 is 4, so 4 is returned.


    *** Constraints ***
    1 <= s.length <= 10^5
    0 <= k <= 25
    s consists of lowercase English letters.

*/

#include <cstring>
#include <string>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 36.52% */
/* Space Beats: 37.83% */

/* Time  Complexity: O(N * 26) --> O(N) */
/* Space Complexity: O(N + 26) --> O(N) */
class Solution {
private:
    static constexpr int MAX_N   = 1e5;
    static constexpr int LETTERS = 26;

    int memo[MAX_N][LETTERS + 1]; // -1            is at index 0,
                                  //  0 (i.e. 'a') is at index 1
                                  //  1 (i.e. 'b') is at index 1, etc.
    
public:
    int longestIdealString(string s, int k)
    {
        const int N = s.size();

        /* Memset */
        memset(memo, 0xff, sizeof(memo));

        return solve(0, -1, s, k);
    }

private:
    int solve(int idx, int prev, string& s, int k)
    {
        const int N = s.size();

        if (idx == N)
            return 0;

        if (memo[idx][prev + 1] != -1)
            return memo[idx][prev + 1];

        int skip = 0;
        int take = 0;

        if (prev == -1)
        {
            skip = 0 + solve(idx+1, prev        , s, k);
            take = 1 + solve(idx+1, s[idx] - 'a', s, k);
        }
        else
        {
            skip = 0 + solve(idx+1, prev, s, k);

            if (abs(prev - (s[idx] - 'a')) <= k)
                take = 1 + solve(idx+1, s[idx] - 'a', s, k);
        }

        return memo[idx][prev+1] = max(skip, take);
    }
};
