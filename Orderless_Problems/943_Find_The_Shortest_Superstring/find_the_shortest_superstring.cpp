/*
    ============
    === HARD ===
    ============

    ==================================
    943) Find the Shortest SuperString
    ==================================

    ============
    Description:
    ============

    Given an array of strings words, return the smallest string that contains
    each string in words as a substring. If there are multiple valid strings of
    the smallest length, return any of them.

    You may assume that no string in words is a substring of another string in
    words.

    ============================================================
    FUNCTION: string shortestSuperstring(vector<string>& words);
    ============================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: words = ["alex","loves","leetcode"]
    Output: "alexlovesleetcode"
    Explanation: All permutations of "alex","loves","leetcode" would also be
                 accepted.

    --- Example 2 ---
    Input: words = ["catg","ctaagt","gcta","ttca","atgcatc"]
    Output: "gctaagttcatgcatc"


    *** Constraints ***
    1 <= words.length <= 12
    1 <= words[i].length <= 20
    words[i] consists of lowercase English letters.
    All the strings of words are unique.

*/

#include <climits>
#include <stack>
#include <string>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 67.66% */
/* Space Beats: 75.25% */

/* Time  Complexity: O(2^N * N^2 + N^2 * L^2) */
/* Space Complexity: O(2^N * N + N^2)         */
class Solution {
public:
    string shortestSuperstring(vector<string>& words)
    {
        const int N = words.size();
        const int FULL_MASK = (1 << N) - 1;

        vector<vector<int>> graph(N, vector<int>(N, 0));

        /* Build the Graph */
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
                graph[i][j] = calc(words[i], words[j]);
        }

        /* DP */
        vector<vector<int>> memo(1 << N, vector<int>(N, INT_MAX));
        vector<vector<int>> path(1 << N, vector<int>(N, -1));

        int last = -1;
        int minimum = INT_MAX;

        for (int mask = 1; mask <= FULL_MASK; mask++)
        {
            for (int j = 0; j < N; j++)
            {
                if ( ! (mask & (1 << j)))
                    continue;

                int previous_mask = mask ^ (1 << j);

                if (previous_mask == 0)
                {
                    memo[mask][j] = words[j].size();
                }
                else
                {
                    for (int k = 0; k < N; k++)
                    {
                        if (memo[previous_mask][k] != INT_MAX &&
                            memo[previous_mask][k] + graph[k][j] < memo[mask][j])
                        {
                            memo[mask][j] = memo[previous_mask][k] + graph[k][j];
                            path[mask][j] = k;
                        }
                    }
                }

                if (mask == FULL_MASK && memo[mask][j] < minimum)
                {
                    minimum = memo[mask][j];
                    last = j;
                }
            }
        }

        /* Reconstruct the Path */
        stack<int> indices;
        int mask = FULL_MASK;

        while (mask > 0)
        {
            indices.push(last);

            const int previous_mask = mask;
            mask ^= (1 << last);
            last = path[previous_mask][last];
        }

        /* Build the Result */
        string result;

        int i = indices.top();
        indices.pop();

        result += words[i];

        while ( ! indices.empty())
        {
            const int j = indices.top();
            indices.pop();

            result += words[j].substr(words[j].size() - graph[i][j]);
            i = j;
        }

        return result;
    }

private:
    int calc(const string& a, const string& b)
    {
        for (int i = 1; i < a.size(); i++)
        {
            if (b.compare(0, a.size() - i, a, i, a.size() - i) == 0)
                return b.size() - a.size() + i;
        }

        return b.size();
    }
};
