/*
    ==============
    === MEDIUM ===
    ==============

    ====================================
    4126) Count Valid K-Distance Strings
    ====================================

    ============
    Description:
    ============

    You are given two integers n and k.

    A string s of length n consisting of lowercase English letters is valid if
    s[i] and s[i + k] are different for every index 0 <= i < n - k.

    Return the number of valid strings of length n, modulo 10^9 + 7.

    ==============================================
    FUNCTION: int countValidStrings(int n, int k);
    ==============================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: n = 3, k = 1
    Output: 16250
    Explanation:
        At index 0, we can have 26 options, from 'a' to 'z'.
        At index 1, we can have 25 options, from 'a' to 'z' except the character at index 0.
        At index 2, we can have 25 options, from 'a' to 'z' except the character at index 1.
        The total number of valid strings is 26 * 25 * 25 = 16250.

    --- Example 2 ---
    Input: n = 3, k = 2
    Output: 16900
    Explanation:
        At index 0, we can have 26 options, from 'a' to 'z'.
        At index 1, we can have 26 options, from 'a' to 'z'.
        At index 2, we can have 25 options since it must be different from the character at index 0.
        The total number of valid strings is 26 * 26 * 25 = 16900.


    *** Constraints ***
    2 <= n <= 10^5
    1 <= k < n

*/

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 100.00% */
/* Space Beats: 100.00% */

/* Time  Complexity: O(logk  +  log(n - k)) */
/* Space Complexity: O(1)                   */
class Solution {
private:
    const int MOD = 1e9 + 7;
    
public:
    int countValidStrings(int n, int k)
    {
        long long result = 1LL;

        result = (result * binary_exponentiation(26, 1LL * k    )) % MOD;
        result = (result * binary_exponentiation(25, 1LL * n - k)) % MOD;

        return result;
    }

private:
    long long binary_exponentiation(long long base, long long exp)
    {
        base %= MOD;

        long long result = 1LL;
        while (exp > 0)
        {
            if (exp & 1)
                result = (result * base) % MOD;

            base = (base * base) % MOD;
            exp >>= 1;
        }

        return result;
    }
};
