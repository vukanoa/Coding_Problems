/*
    ============
    === HARD ===
    ============

    ========================================================
    1830) Minimum Number of Operations to Mkae String Sorted
    ========================================================

    ============
    Description:
    ============

    You are given a string s (0-indexed).
    You are asked to perform the following operation on s until you get a
    sorted string:

        + Find the largest index i such that 1 <= i < s.length and s[i] < s[i-1]

        + Find the largest index j such that i <= j < s.length and s[k] < s[i-1]
          for all the possible values of k in the range [i, j] inclusive.

        + Swap the two characters at indices i - 1.

        + Reverse the suffix starting at index i.

    Return the number of operations needed to make the string sorted. Since the
    answer can be too large, return it modulo 109 + 7.

    =========================================
    FUNCTION: int makeStringSorted(string s);
    =========================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: s = "cba"
    Output: 5
    Explanation: The simulation goes as follows:
    Operation 1: i=2, j=2. Swap s[1] and s[2] to get s="cab", then reverse the suffix starting at 2. Now, s="cab".
    Operation 2: i=1, j=2. Swap s[0] and s[2] to get s="bac", then reverse the suffix starting at 1. Now, s="bca".
    Operation 3: i=2, j=2. Swap s[1] and s[2] to get s="bac", then reverse the suffix starting at 2. Now, s="bac".
    Operation 4: i=1, j=1. Swap s[0] and s[1] to get s="abc", then reverse the suffix starting at 1. Now, s="acb".
    Operation 5: i=2, j=2. Swap s[1] and s[2] to get s="abc", then reverse the suffix starting at 2. Now, s="abc".

    --- Example 2 ---
    Input: s = "aabaa"
    Output: 2
    Explanation: The simulation goes as follows:
    Operation 1: i=3, j=4. Swap s[2] and s[4] to get s="aaaab", then reverse the substring starting at 3. Now, s="aaaba".
    Operation 2: i=4, j=4. Swap s[3] and s[4] to get s="aaaab", then reverse the substring starting at 4. Now, s="aaaab".


    *** Constraints ***
    1 <= s.length <= 3000
    s consists only of lowercase English letters.

*/

#include <string>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 9.21% */
/* Space Beats: 6.58% */

/* Time Complexity:  O(N * 26 * 26 + N * log(MOD)) */
/* Space Complexity: O(N + 26)                     */
class Combinatorics {
private:
    const int MOD = 1e9 + 7;
    const int N = 3005;

    vector<long long> fact;
    vector<long long> inv_fact;

public:
    Combinatorics()
    {
        fact.resize(N, 1);
        inv_fact.resize(N, 1);

        precalc();
    }

    long long mod(long long x)
    {
        return (x % MOD + MOD) % MOD;
    }

    long long add(long long a, long long b)
    {
        return mod(a + b);
    }

    long long sub(long long a, long long b)
    {
        return mod(a - b);
    }

    long long mul(long long a, long long b)
    {
        return mod(a * b);
    }

    long long mod_pow(long long a, long long b)
    {
        long long result = 1;

        while (b)
        {
            if (b & 1)
                result = mul(result, a);

            a = mul(a, a);
            b >>= 1;
        }

        return result;
    }

    long long inverse(long long x)
    {
        return mod_pow(x, MOD - 2);
    }

    long long divide(long long a, long long b)
    {
        return mul(a, inverse(b));
    }

    void precalc()
    {
        for (int i = 1; i < N; i++)
            fact[i] = mul(fact[i - 1], i);

        inv_fact[N - 1] = inverse(fact[N - 1]);

        for (int i = N - 2; i >= 0; i--)
            inv_fact[i] = mul(inv_fact[i + 1], i + 1);
    }

    long long nCr(long long n, long long r)
    {
        if (r > n || r < 0)
            return 0;

        return mul(fact[n], mul(inv_fact[r], inv_fact[n - r]));
    }

    long long nPr(long long n, long long r)
    {
        if (r > n || r < 0)
            return 0;

        return mul(fact[n], inv_fact[n - r]);
    }

    long long factorial(long long n)
    {
        if (n < 0)
            return 0;

        return fact[n];
    }

    long long inverse_factorial(long long n)
    {
        if (n < 0)
            return 0;

        return inv_fact[n];
    }

    long long find_rank(const string &s)
    {
        const int N = s.size();

        vector<int> freq(26, 0);

        for (const char& chr : s)
            ++freq[chr - 'a'];

        long long rank = 1;

        for (int i = 0; i < N; i++)
        {
            for (char chr = 'a'; chr < s[i]; chr++)
            {
                const int idx = chr - 'a';

                if (freq[idx] == 0)
                    continue;

                --freq[idx];

                long long numerator = factorial(N - i - 1);
                long long denominator = 1;

                for (int j = 0; j < 26; j++)
                {
                    if (freq[j] > 0)
                        denominator = mul(denominator, factorial(freq[j]));
                }

                long long contribution = divide(numerator, denominator);

                rank = add(rank, contribution);

                ++freq[idx];
            }

            --freq[s[i] - 'a'];
        }

        return rank;
    }
};

class Solution {
private:
    const int MOD = 1e9 + 7;

public:
    int makeStringSorted(string s)
    {
        Combinatorics comb;

        long long rank = comb.find_rank(s);

        return (rank - 1) % MOD;
    }
};
