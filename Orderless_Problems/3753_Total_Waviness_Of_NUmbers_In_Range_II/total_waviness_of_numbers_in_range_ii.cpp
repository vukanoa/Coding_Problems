/*
    ============
    === HARD ===
    ============

    ===========================================
    3753) Total Waviness of Numbers in Range II
    ===========================================

    ============
    Description:
    ============

    You are given two integers num1 and num2 representing an inclusive range
    [num1, num2].

    The waviness of a number is defined as the total count of its peaks and
    valleys:

        + A digit is a peak if it is strictly greater than both of its
          immediate neighbors.

        + A digit is a valley if it is strictly less than both of its immediate
          neighbors.

        + The first and last digits of a number cannot be peaks or valleys.

        + Any number with fewer than 3 digits has a waviness of 0.

    Return the total sum of waviness for all numbers in the range [num1, num2]. 

    ==================================================================
    FUNCTION: long long totalWaviness(long long num1, long long num2);
    ==================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: num1 = 120, num2 = 130
    Output: 3
    Explanation:
    In the range [120, 130]:
        120: middle digit 2 is a peak, waviness = 1.
        121: middle digit 2 is a peak, waviness = 1.
        130: middle digit 3 is a peak, waviness = 1.
        All other numbers in the range have a waviness of 0.
    Thus, total waviness is 1 + 1 + 1 = 3.

    --- Example 2 ---
    Input: num1 = 198, num2 = 202
    Output: 3
    Explanation:
    In the range [198, 202]:
        198: middle digit 9 is a peak, waviness = 1.
        201: middle digit 0 is a valley, waviness = 1.
        202: middle digit 0 is a valley, waviness = 1.
        All other numbers in the range have a waviness of 0.
    Thus, total waviness is 1 + 1 + 1 = 3.

    --- Example 3 ---
    Input: num1 = 4848, num2 = 4848
    Output: 2
    Explanation:
    Number 4848: the second digit 8 is a peak, and the third digit 4 is a
                 valley, giving a waviness of 2.


    *** Constraints ***
    1 <= num1 <= num2 <= 10^15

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

/* Time  Beats: 72.88% */
/* Space Beats: 90.68% */

/* Time  Complexity: O(16 * 2 * 2 * 11 * 11) */
/* Space Complexity: O(16 * 2 * 2 * 11 * 11) */
class Solution {
private:
    long long memo[16][2][11][11];
    long long memo_count[16][2];

public:
    long long totalWaviness(long long num1, long long num2)
    {
        return prefix_waviness(num2) - prefix_waviness(num1 - 1);
    }

private:
    long long prefix_waviness(long long num)
    {
        if (num <= 0)
            return 0;

        string str_num = to_string(num);

        /* Memset */
        memset(memo, 0xff, sizeof(memo));
        memset(memo_count, 0xff, sizeof(memo_count));

        return solve(0, 1, -1, -1, str_num);
    }

    long long solve(int idx, bool tight, int prev_prev_digit, int prev_digit, const string& str_num)
    {
        const int N = str_num.size();

        if (idx == N)
            return 0;

        if (memo[idx][tight][prev_prev_digit + 1][prev_digit + 1] != -1)
            return memo[idx][tight][prev_prev_digit + 1][prev_digit + 1];

        int limit_digit = tight ? str_num[idx] - '0' : 9;

        long long skip = 0LL;
        long long take = 0LL;

        for (int curr_digit = 0; curr_digit <= limit_digit; curr_digit++)
        {
            bool next_tight = tight && (curr_digit == limit_digit);

            if (prev_digit == -1 && curr_digit == 0)
            {
                skip += solve(idx + 1, next_tight, -1, -1, str_num);
            }
            else
            {
                int contribution = 0;

                if (prev_prev_digit != -1)
                {
                    if ((prev_digit > prev_prev_digit && prev_digit > curr_digit) ||
                        (prev_digit < prev_prev_digit && prev_digit < curr_digit))
                    {
                        contribution = 1;
                    }
                }

                take += contribution * count(idx + 1, next_tight, str_num) +
                        solve(idx + 1, next_tight, prev_digit, curr_digit, str_num);
            }
        }

        return memo[idx][tight][prev_prev_digit + 1][prev_digit + 1] = skip + take;
    }

    long long count(int idx, bool tight, const string& str_num)
    {
        const int N = str_num.size();

        if (idx == N)
            return 1;

        if (memo_count[idx][tight] != -1)
            return memo_count[idx][tight];

        int limit_digit = tight ? str_num[idx] - '0' : 9;

        long long result = 0LL;
        for (int digit = 0; digit <= limit_digit; digit++)
        {
            bool next_tight = tight && (digit == limit_digit);

            result += count(idx+1, next_tight, str_num);
        }

        return memo_count[idx][tight] = result;
    }
};
