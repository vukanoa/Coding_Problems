/*
    ==============
    === MEDIUM ===
    ==============

    ==========================================
    2320) Count Number of Ways to Place Houses
    ==========================================

    ============
    Description:
    ============

    There is a street with n * 2 plots, where there are n plots on each side of
    the street. The plots on each side are numbered from 1 to n. On each plot,
    a house can be placed.

    Return the number of ways houses can be placed such that no two houses are
    adjacent to each other on the same side of the street. Since the answer may
    be very large, return it modulo 109 + 7.

    =====
    Note: that if a house is placed on the ith plot on one side of the street,
          a house can also be placed on the ith plot on the other side of the
          street. 
    =====

    ==========================================
    FUNCTION: int countHousePlacements(int n);
    ==========================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: n = 1
    Output: 4
    Explanation: 
    Possible arrangements:
    1. All plots are empty.
    2. A house is placed on one side of the street.
    3. A house is placed on the other side of the street.
    4. Two houses are placed, one on each side of the street.


    --- Example 2 ---
    Input: n = 2
    Output: 9
    Explanation: The 9 possible arrangements are shown in the diagram above.


    *** Constraints ***
    1 <= n <= 10^4

*/

/*
    ------------
    --- IDEA ---
    ------------

    Basic DP.

*/

/* Time  Beats: 70.16% */
/* Space Beats: 79.44% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(1) */
#include <cstring>
class Solution_Bottom_Up__Tabulation {
public:
    int countHousePlacements(int n)
    {
        const int MOD = 1e9 + 7;

        if (n == 1)
            return 4;

        int next_next = 2;
        int next      = 3;

        for (int i = 3; i <= n; i++)
        {
            int curr = (next + next_next) % MOD;

            next_next = next;
            next      = curr;
        }

        return 1LL * next * next % MOD;
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 55.24% */
/* Space Beats: 52.82% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution_Top_Down__Memoization {
private:
    static constexpr int MAX_N = 1e5;
    int memo[MAX_N];

    const int MOD = 1e9 + 7;

public:
    int countHousePlacements(int n)
    {
        /* Memset */
        memset(memo, 0xff, sizeof(memo));

        /* Solve */
        int result = solve(n);

        return 1LL * result * result % MOD;
    }

private:
    int solve(int idx)
    {
        if (idx == 0)
            return 1;

        if (idx == 1)
            return 2;

        if (idx == 2)
            return 3;

        if (memo[idx] != -1)
            return memo[idx];

        int prev      = solve(idx-1);
        int prev_prev = solve(idx-2);

        return memo[idx] = (prev + prev_prev) % MOD;
    }
};
