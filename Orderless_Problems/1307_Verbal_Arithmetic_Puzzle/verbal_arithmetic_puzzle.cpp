/*
    ============
    === HARD ===
    ============

    ==============================
    1307) Verbal Arithmetic Puzzle
    ==============================

    ============
    Description:
    ============

    Given an equation, represented by words on the left side and the result on
    the right side.

    You need to check if the equation is solvable under the following rules:

        + Each character is decoded as one digit (0 - 9).

        + No two characters can map to the same digit.

        + Each words[i] and result are decoded as one number without leading
          zeros.

        + Sum of numbers on the left side (words) will equal to the number on
          the right side (result).

    Return true if the equation is solvable, otherwise return false.

    ================================================================
    FUNCTION: bool isSolvable(vector<string>& words, string result);
    ================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: words = ["SEND","MORE"], result = "MONEY"
    Output: true
    Explanation: Map 'S'-> 9, 'E'->5, 'N'->6, 'D'->7, 'M'->1, 'O'->0, 'R'->8, 'Y'->'2'
    Such that: "SEND" + "MORE" = "MONEY" ,  9567 + 1085 = 10652

    --- Example 2 ---
    Input: words = ["SIX","SEVEN","SEVEN"], result = "TWENTY"
    Output: true
    Explanation: Map 'S'-> 6, 'I'->5, 'X'->0, 'E'->8, 'V'->7, 'N'->2, 'T'->1, 'W'->'3', 'Y'->4
    Such that: "SIX" + "SEVEN" + "SEVEN" = "TWENTY" ,  650 + 68782 + 68782 = 138214

    --- Example 3 ---
    Input: words = ["LEET","CODE"], result = "POINT"
    Output: false
    Explanation: There is no possible mapping to satisfy the equation, so we return false.
    Note that two different characters cannot map to the same digit.


    *** Constraints ***
    2 <= words.length <= 5
    1 <= words[i].length, result.length <= 7
    words[i], result contain only uppercase English letters.
    The number of different characters used in the expression is at most 10.

*/

#include <algorithm>
#include <string>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats:  5.77% */
/* Space Beats: 90.38% */

/* Time  Complexity: O(10! * L)    */
/* Space Complexity: O(10 + L + W) */
class Solution {
public:
    bool isSolvable(vector<string>& words, string result)
    {
        for (const auto& word : words)
            add_to_chars(word);

        add_to_chars(result);
        vector<int> matching(26, -1), taken(10, 0);
        return dfs(0, matching, taken, words, result);
    }

private:
    vector<char> chars;
    int initials[26];
    int chr_to_idx[26];

    void add_to_chars(const string& word)
    {
        if (word.size() > 1)
            initials[word[0] - 'A'] = 1;

        for (const char& chr : word)
        {
            if (find(chars.begin(), chars.end(), chr) == chars.end())
            {
                chars.push_back(chr);
                chr_to_idx[chr - 'A'] = chars.size() - 1;
            }
        }
    }


    bool evaluate(vector<int>& matching, vector<string>& words, string& result)
    {
        int left = 0;

        for (auto& word : words)
        {
            int curr = 0;
            for (const char& chr : word)
                curr = curr * 10 + matching[chr_to_idx[chr - 'A']];

            left += curr;
        }

        int right = 0;
        for (const char& chr : result)
            right = right * 10 + matching[chr_to_idx[chr - 'A']];

        return left == right;
    }

    bool dfs(int i, vector<int>& matching, vector<int>& taken, vector<string>& words, string& result)
    {
        if (i == chars.size())
            return evaluate(matching, words, result);

        for (int j = 0; j < 10; j++)
        {
            if ((initials[chars[i] - 'A'] == 1 && j == 0) || taken[j])
                continue;

            taken[j]    = 1;
            matching[i] = j;

            if (dfs(i + 1, matching, taken, words, result))
                return true;

            taken[j] = 0;
        }

        return false;
    }
};
