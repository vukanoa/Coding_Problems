/*
    ============
    === EASY ===
    ============

    =============================
    4153) Maximum Reachable Level
    =============================

    ============
    Description:
    ============

    You are given four integers x, fastRate, slowRate, and t, where x is the
    current level and t is the total available time in minutes.

    Advancing from any level p to level p + 1 follows these rules:

        + It takes fastRate minutes if p < 70.
        + It takes slowRate minutes if p >= 70.
        + A level is gained only after its full required time has elapsed.
        + The level cannot exceed 100.

    Return the maximum level achievable within t minutes.

    =================================================================
    FUNCTION: int maxLevel(int x, int fastRate, int slowRate, int t);
    =================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: x = 68, fastRate = 2, slowRate = 5, t = 9
    Output: 71
    Explanation:
        Advancing from level 68 to level 70 takes 2 + 2 = 4 minutes.
        Advancing from level 70 to level 71 takes another 5 minutes, bringing the total to 4 + 5 = 9 minutes.
        All 9 minutes are used, so no further level can be gained.
        Therefore, the maximum achievable level is 71.

    --- Example 2 ---
    Input: x = 70, fastRate = 2, slowRate = 5, t = 12
    Output: 72
    Explanation:
        Advancing from level 70 to level 71 takes 5 minutes.
        Advancing from level 71 to level 72 takes another 5 minutes, bringing the total to 5 + 5 = 10 minutes.
        The remaining 2 minutes are insufficient to reach level 73.
        Therefore, the maximum achievable level is 72.


    *** Constraints ***
    1 <= x <= 100
    1 <= fastRate <= slowRate <= 100
    1 <= t <= 1000

*/

#include <algorithm>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 26.47% */
/* Space Beats: 19.02% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(1) */
class Solution {
public:
    int maxLevel(int x, int fastRate, int slowRate, int t)
    {
        int curr_time = 0;

        for (;;)
        {
            if (x < 70)
                curr_time += fastRate;
            else
                curr_time += slowRate;

            if (curr_time > t)
                break;

            ++x;
        }

        return min(100, x);
    }
};
