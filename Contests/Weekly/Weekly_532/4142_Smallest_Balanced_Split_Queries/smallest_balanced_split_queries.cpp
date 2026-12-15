/*
    ============
    === HARD ===
    ============

    =====================================
    4142) Smallest Balanced Split Queries
    =====================================

    ============
    Description:
    ============

    You are given a string s of length n consisting of lowercase English
    letters, and an array of strings queries, where queries[j] = "cjdj" is a
    string of two characters with cj <= dj.

    For a query queries[j], only letters that fall in the range from cj to dj
    inclusive are counted. Every other letter of s is ignored.

    An index i, where 0 <= i < n - 1, is a balanced split for that query if the
    number of distinct letters in the substring s[0..i] equals the number of
    distinct letters in the substring s[i + 1..n - 1].

    Return an integer array ans, where ans[j] is the smallest balanced split
    for queries[j], or -1 if none exists.

    ========================================================================
    FUNCTION: vector<int> balancedSplits(string s, vector<string>& queries);
    ========================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: s = "abcba", queries = ["ac","aa","bb","yz"]
    Output: [-1,0,1,0]
    +-------+-----+---------+------------+-----------------+-------------+--------+
    | Query | i   | s[0..i] | Left count | s[i+1..n-1]     | Right count | Answer |
    +-------+-----+---------+------------+-----------------+-------------+--------+
    | "ac"  | 0   | "a"     | 1          | "bcba"          | 3           |        |
    |       | 1   | "ab"    | 2          | "cba"           | 3           | -1     |
    |       | 2   | "abc"   | 3          | "ba"            | 2           |        |
    |       | 3   | "abcb"  | 3          | "a"             | 1           |        |
    +-------+-----+---------+------------+-----------------+-------------+--------+
    | "aa"  | 0   | "a"     | 1          | "___a"          | 1           | 0      |
    +-------+-----+---------+------------+-----------------+-------------+--------+
    | "bb"  | 1   | "_b"    | 1          | "_b_"           | 1           | 1      |
    +-------+-----+---------+------------+-----------------+-------------+--------+
    | "yz"  | 0   | "_"     | 0          | "____"          | 0           | 0      |
    +-------+-----+---------+------------+-----------------+-------------+--------+
    Thus, ans = [-1, 0, 1, 0].


    --- Example 2 ---
    Input: s = "aabbc", queries = ["ac","ab","cc","dz"]
    Output: [2,1,-1,0]
    Explanation:
    +-------+-----+---------+-------------+-----------------+-------------+--------+
    | Query | i   | s[0..i] | Left count  | s[i+1..n-1]     | Right count | Answer |
    +-------+-----+---------+-------------+-----------------+-------------+--------+
    | "ac"  | 2   | "aab"   | 2           | "bc"            | 2           | 2      |
    +-------+-----+---------+-------------+-----------------+-------------+--------+
    | "ab"  | 1   | "aa"    | 1           | "bb_"           | 1           | 1      |
    +-------+-----+---------+-------------+-----------------+-------------+--------+
    | "cc"  | 0   | "_"     | 0           | "___c"          | 1           |        |
    |       | 1   | "__"    | 0           | "__c"           | 1           |        |
    |       | 2   | "___"   | 0           | "_c"            | 1           | -1     |
    |       | 3   | "____"  | 0           | "c"             | 1           |        |
    +-------+-----+---------+-------------+-----------------+-------------+--------+
    | "dz"  | 0   | "_"     | 0           | "____"          | 0           | 0      |
    +-------+-----+---------+-------------+-----------------+-------------+--------+
    Thus, ans = [2, 1, -1, 0].


    --- Example 3 ---
    Input: s = "ab", queries = ["ab","aa","yz"]
    Output: [0,-1,0]
    Explanation:
    +-------+-----+---------+------------+-----------------+-------------+--------+
    | Query | i   | s[0..i] | Left count | s[i+1..n-1]     | Right count | Answer |
    +-------+-----+---------+------------+-----------------+-------------+--------+
    | "ab"  | 0   | "a"     | 1          | "b"             | 1           | 0      |
    | "aa"  | 0   | "a"     | 1          | "_"             | 0           | -1     |
    | "yz"  | 0   | "_"     | 0          | "_"             | 0           | 0      |
    +-------+-----+---------+------------+-----------------+-------------+--------+
    Thus, ans = [0, -1, 0].


    *** Constraints ***
    2 <= n == s.length <= 10^5
    s consists of lowercase English letters.
    1 <= queries.length <= 10^5
    queries[j].length == 2
    queries[j] consists of lowercase English letters.
    queries[j][0] <= queries[j][1]

*/

#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 40.00% */
/* Space Beats: 53.33% */

/* Time  Complexity: O(26^2 * N  +  Q) */
/* Space Complexity: O(26^2)           */
class Solution {
public:
    vector<int> balancedSplits(string s, vector<string>& queries)
    {
        const int N = s.size();

        int prefix[26][26] = {};

        for (char start_chr = 'a'; start_chr <= 'z'; start_chr++)
        {
            for (char end_chr = start_chr; end_chr <= 'z'; end_chr++)
            {
                int global_freq[26] = {};

                int left_unique_count  = 0;
                int right_unique_count = 0;

                for (int i = 0; i < N; i++)
                {
                    char chr = s[i];
                    if (start_chr <= chr && chr <= end_chr)
                    {
                        if (global_freq[chr - 'a'] == 0)
                            ++right_unique_count;

                        ++global_freq[chr - 'a'];
                    }
                }

                int current_freq[26] = {};
                int smallest_balanced_split_index = -1;

                for (int i = 0; i < N; i++)
                {
                    char chr = s[i];

                    if (start_chr <= chr && chr <= end_chr)
                    {
                        if (current_freq[chr - 'a'] == 0)
                            ++left_unique_count;

                        ++current_freq[chr - 'a'];

                        if (global_freq[chr - 'a'] - current_freq[chr - 'a'] == 0)
                            --right_unique_count;
                    }

                    if (left_unique_count == right_unique_count)
                    {
                        smallest_balanced_split_index = i;
                        break;
                    }
                }

                prefix[start_chr - 'a'][end_chr - 'a'] = smallest_balanced_split_index;
            }
        }

        const int M = queries.size();
        vector<int> ans(M);

        for (int i = 0; i < M; i++)
        {
            const char& start = queries[i][0];
            const char& end   = queries[i][1];

            ans[i] = prefix[start - 'a'][end - 'a'];
        }

        return ans;
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 87.27% */
/* Space Beats: 72.23% */

/* Time Complexity:  O(N  +  Q  +  26 * Q) */
/* Space Complexity: O(N  +  Q  +  26    ) */
class Solution_Optimized_Using_Memoization {
public:
    vector<int> balancedSplits(string s, vector<string>& queries)
    {
        const int N = s.size();
        const int Q = queries.size();

        vector<int> leftmost_idx (26, -1);
        vector<int> rightmost_idx(26, -1);

        for (int i = 0; i < N; i++)
        {
            char& chr = s[i];

            if (leftmost_idx[chr - 'a'] == -1) // -1 <==> NOT assigned
                leftmost_idx[chr - 'a'] = i;

            rightmost_idx[chr - 'a'] = i;
        }

        vector<int> indices;
        for (int chr_idx = 0; chr_idx < 26; chr_idx++)
        {
            if (leftmost_idx[chr_idx] == -1)
                continue;

            indices.push_back( leftmost_idx[chr_idx]);
            indices.push_back(rightmost_idx[chr_idx]);
        }

        /* Sort */
        sort(indices.begin(), indices.end());

        unordered_map<string, int> memo;

        vector<int> result;
        for (const auto& query : queries)
        {
            if ( ! memo.count(query))
                memo[query] = solve(s, indices, query);

            result.push_back( memo[query] );
        }

        return result;
    }

private:
    int solve(const string& s, const vector<int>& indices, const string& query)
    {
        const char& start_chr = query[0];
        const char& end_chr   = query[1];

        vector<int> vec;
        for (int idx : indices)
        {
            if (start_chr <= s[idx] && s[idx] <= end_chr)
                vec.push_back(idx);
        }

        int distinct = vec.size() / 2; // Distinct character count
        if (distinct == 0)
            return 0;

        // THis is checking whether the last occurrence of the "distinct"-th
        // character is strictly before the first occurrence of the
        // "(distinct + 1)"-th character.
        //
        // if it is then
        //     that index IS the SMALLEST BALANCED SPLIT,
        // else
        //     NO balanced split exists.
        //
        return vec[distinct - 1] < vec[distinct] ? vec[distinct - 1] : -1;
    }
};
