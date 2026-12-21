/*
    ============
    === EASY ===
    ============

    =======================================
    4144) Sum of Subarray Extremum Ratios I
    =======================================

    ============
    Description:
    ============

    You are given an integer array nums.

    For a subarray, let:

        + mx be the maximum value of the subarray.
        + mn be the minimum value of the subarray.

    The extremum ratio of a subarray is defined as mx / mn, where the division
    is performed exactly without rounding. For example:

        3 / 2 = 1.5 and 7 / 4 = 1.75.

    Return the sum of the extremum ratios of all subarrays of nums.

    Answers within 10-5 of the actual answer will be accepted. Standard 64-bit
    floating-point types, such as double in C++ and Java, Number in JavaScript,
    and float in Python, provide sufficient precision to meet this tolerance.

    =====================================================
    FUNCTION: double extremumRatioSum(vector<int>& nums);
    =====================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [1,3,2]
    Output: 10.50000

    --- Example 2 ---
    Input: nums = [3,7]
    Output: 4.33333

    --- Example 3 ---
    Input: nums = [6,6,6,6,6]
    Output: 15.00000


    *** Constraints ***
    1 <= nums.length <= 100
    1 <= nums[i] <= 100

*/

#include <climits>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 77.78% */
/* Space Beats: 55.56% */

/* Time  Complexity: O(N^2) */
/* Space Complexity: O(N^2) */
class Solution {
public:
    double extremumRatioSum(vector<int>& nums)
    {
        const int N = nums.size();
        double result = 0.0;

        for (int i = 0; i < N; i++)
        {
            int mx = INT_MIN;
            int mn = INT_MAX;
            for (int j = i; j < N; j++)
            {
                mx = max(mx, nums[j]);
                mn = min(mn, nums[j]);

                result += 1.0 * mx / mn;
            }
        }

        return result;
    }
};
