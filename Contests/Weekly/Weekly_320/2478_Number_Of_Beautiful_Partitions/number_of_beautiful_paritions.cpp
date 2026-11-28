/*
    ============
    === HARD ===
    ============

    ====================================
    2478) Number of Beautiful Partitions
    ====================================

    ============
    Description:
    ============

    You are given a string s that consists of the digits '1' to '9' and two
    integers k and minLength.

    A partition of s is called beautiful if:

        + s is partitioned into k non-intersecting substrings.

        + Each substring has a length of at least minLength.

        + Each substring starts with a prime digit and ends with a non-prime
          digit. Prime digits are '2', '3', '5', and '7', and the rest of the
          digits are non-prime.

    Return the number of beautiful partitions of s. Since the answer may be
    very large, return it modulo 109 + 7.

    A substring is a contiguous sequence of characters within a string.

    ==================================================================
    FUNCTION: int beautifulPartitions(string s, int k, int minLength);
    ==================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: s = "23542185131", k = 3, minLength = 2
    Output: 3
    Explanation: There exists three ways to create a beautiful partition:
    "2354 | 218 | 5131"
    "2354 | 21851 | 31"
    "2354218 | 51 | 31"

    --- Example 2 ---
    Input: s = "23542185131", k = 3, minLength = 3
    Output: 1
    Explanation: There exists one way to create a beautiful partition: "2354 |
    218 | 5131".

    --- Example 3 ---
    Input: s = "3312958", k = 3, minLength = 1
    Output: 1
    Explanation: There exists one way to create a beautiful partition: "331 |
    29 | 58".


    *** Constraints ***
    1 <= k, minLength <= s.length <= 1000
    s consists of the digits '1' to '9'.

*/

#include <cstring>
#include <string>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 33.33% */
/* Space Beats: 74.75% */

/* Time  Complexity: O(N * k) */
/* Space Complexity: O(N * k) */
class Solution_Top_Down__Memoization {
private:
    const int MOD = 1e9 + 7;
    const int prime_mask = 0xAC; // 1010 1100
                                 // 7654 3210

    long long memo[1001][1001];

public:
    int beautifulPartitions(string s, int k, int minLength)
    {
        const int N = s.size();

        if ( ! is_prime(s[0]) ||
               is_prime(s[N-1]))
        {
            return 0;
        }

        if (N < k * minLength)
            return 0;

        /* Memset */
        memset(memo, 0xff, sizeof(memo));

        /* Solve */
        return solve(0, k, minLength, s);
    }

private:
    inline bool is_prime(char chr_digit)
    {
        return prime_mask & (1 << (chr_digit - '0'));
    }

    int solve(int idx, int rem_k, int min_len, string& s)
    {
        const int N = s.size();

        if (rem_k == 0)
            return idx == N ? 1 : 0;

        if (N - idx < rem_k * min_len) // There are NOT ENOUGH remaining elems
            return 0;

        if (memo[idx][rem_k] != -1)
            return memo[idx][rem_k];

        if ( ! is_prime(s[idx])) // We CANNOT BEGIN at this index
            return memo[idx][rem_k] = 0;


        long long result = 0LL;
        for (int end_idx = idx + min_len - 1; end_idx < N; end_idx++)
        {
            if (is_prime(s[end_idx]))
                continue;

            if (end_idx + 1 < N &&  ! is_prime(s[end_idx + 1]))
                continue;

            result = (result + solve(end_idx + 1, rem_k - 1, min_len, s)) % MOD;
        }

        return memo[idx][rem_k] = result;
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 68.69% */
/* Space Beats: 12.12% */

/* Time  Complexity: O(N * k) */
/* Space Complexity: O(N * k) */
class Solutionx_Bottom_Up__Tabulation {
private:
    const int MOD = 1e9 + 7;

    const int prime_mask = 0xAC; // 1010 1100
                                 // 7654 3210

public:
    int beautifulPartitions(string s, int k, int minLength)
    {
        const int N = s.size();

        if ( ! is_prime(s[0]) ||
               is_prime(s[N-1]))
        {
            return 0;
        }

        if (N < k * minLength)
            return 0;

        vector<vector<long long>> dp(N+1, vector<long long>(k+1, 0));
        dp[N][0] = 1;

        for (int rem_k = 1; rem_k <= k; rem_k++)
        {
            long long suffix_sum = 0LL;

            for (int idx = N-1; idx >= 0; idx--)
            {
                const int end_idx = idx + minLength - 1;

                if (end_idx >= N)
                    continue;
                
                // Current substring ENDS with a NON-prime, &&
                // Next    substring either does NOT exist or it BEGINS with a PRIME
                if ( ! is_prime(s[end_idx]) &&
                    (end_idx == N-1 || is_prime(s[end_idx + 1])))
                {
                    suffix_sum = (suffix_sum + dp[end_idx + 1][rem_k - 1]) % MOD;
                }

                if (is_prime(s[idx]))
                    dp[idx][rem_k] = suffix_sum;
            }
        }

        return dp[0][k];
    }

private:
    inline bool is_prime(char chr_digit)
    {
        return prime_mask & (1 << (chr_digit - '0'));
    }
};
