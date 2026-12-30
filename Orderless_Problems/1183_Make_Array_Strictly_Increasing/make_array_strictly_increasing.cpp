/*
    ============
    === HARD ===
    ============

    ====================================
    1187) Make Array Strictly Increasing
    ====================================

    ============
    Description:
    ============

    Given two integer arrays arr1 and arr2, return the minimum number of
    operations (possibly zero) needed to make arr1 strictly increasing.

    In one operation, you can choose two indices 0 <= i < arr1.length and 0 <=
    j < arr2.length and do the assignment arr1[i] = arr2[j].

    If there is no way to make arr1 strictly increasing, return -1.

    ========================================================================
    FUNCTION: int makeArrayIncreasing(vector<int>& arr1, vector<int>& arr2);
    ========================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: arr1 = [1,5,3,6,7], arr2 = [1,3,2,4]
    Output: 1
    Explanation: Replace 5 with 2, then arr1 = [1, 2, 3, 6, 7].

    --- Example 2 ---
    Input: arr1 = [1,5,3,6,7], arr2 = [4,3,1]
    Output: 2
    Explanation: Replace 5 with 3 and then replace 3 with 4. arr1 = [1, 3, 4,
                 6, 7].

    --- Example 3 ---
    Input: arr1 = [1,5,3,6,7], arr2 = [1,6,3,3]
    Output: -1
    Explanation: You can't make arr1 strictly increasing.


    *** Constraints ***
    1 <= arr1.length, arr2.length <= 2000
    0 <= arr1[i], arr2[i] <= 10^9

*/

#include <algorithm>
#include <climits>
#include <unordered_map>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 51.21% */
/* Space Beats: 62.10% */

/* Time  Complexity: O(N^2) */
/* Space Complexity: O(N^2) */
class Solution_Top_Down__Memoization {
private:
    unordered_map<int, int> memo[2001];

public:
    int makeArrayIncreasing(vector<int>& arr1, vector<int>& arr2)
    {
        const int N = arr1.size();

        /* Sort */
        sort(arr2.begin(), arr2.end());

        /* Solve */
        int result = solve(0, INT_MIN, arr1, arr2);

        return result >= 2001 ? -1 : result;
    }

private:
    int solve(int i, int previous, vector<int>& arr1, vector<int>& arr2)
    {
        const int N = arr1.size();
        const int M = arr2.size();

        if (i == N)
            return 0;

        if (memo[i].count(previous))
            return memo[i][previous];

        int take = 2001;
        int skip = 2001;

        auto it = upper_bound(arr2.begin(), arr2.end(), previous);

        if (it != arr2.end())
            take = 1 + solve(i+1, *it    , arr1, arr2);

        if (previous < arr1[i])
            skip = 0 + solve(i+1, arr1[i], arr1, arr2);

        return memo[i][previous] = min(take, skip);
    }
};
