/*
    ============
    === HARD ===
    ============

    ===========================
    517) Super Washing Machines
    ===========================

    ============
    Description:
    ============

    You have n super washing machines on a line. Initially, each washing
    machine has some dresses or is empty.

    For each move, you could choose any m (1 <= m <= n) washing machines, and
    pass one dress of each washing machine to one of its adjacent washing
    machines at the same time.

    Given an integer array machines representing the number of dresses in each
    washing machine from left to right on the line, return the minimum number
    of moves to make all the washing machines have the same number of dresses.
    If it is not possible to do it, return -1.

    ==================================================
    FUNCTION: int findMinMoves(vector<int>& machines);
    ==================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: machines = [1,0,5]
    Output: 3
    Explanation:
    1st move:    1     0 <-- 5    =>    1     1     4
    2nd move:    1 <-- 1 <-- 4    =>    2     1     3
    3rd move:    2     1 <-- 3    =>    2     2     2

    --- Example 2 ---
    Input: machines = [0,3,0]
    Output: 2
    Explanation:
    1st move:    0 <-- 3     0    =>    1     2     0
    2nd move:    1     2 --> 0    =>    1     1     1

    --- Example 3 ---
    Input: machines = [0,2,0]
    Output: -1
    Explanation:
    It's impossible to make all three washing machines have the same number of
    dresses.


    *** Constraints ***
    n == machines.length
    1 <= n <= 10^4
    0 <= machines[i] <= 10^5

*/

#include <numeric>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 100.00% */
/* Space Beats:   6.35% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
public:
    int findMinMoves(vector<int>& machines)
    {
        const int N = machines.size();

        int sum = accumulate(machines.begin(), machines.end(), 0);
        if (sum % N != 0)
            return -1;

        int average = sum / N;

        vector<int> prefix_sum(N, 0), suffix_sum(N, 0);

        for (int i = 1; i < N; i++)
            prefix_sum[i] = prefix_sum[i - 1] + machines[i - 1];

        for (int i = N - 2; i >= 0; i--)
            suffix_sum[i] = suffix_sum[i + 1] + machines[i + 1];

        int min_moves = 0;
        for (int i = 0; i < N; i++)
        {
            int expected_left  = i * average;
            int expected_right = (N - i - 1) * average;

            int left_deficit  = max(0, expected_left  - prefix_sum[i]);
            int right_deficit = max(0, expected_right - suffix_sum[i]);

            min_moves = max(min_moves, left_deficit + right_deficit);
        }

        return min_moves;
    }
};
