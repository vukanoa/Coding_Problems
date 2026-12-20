/*
    ==============
    === MEDIUM ===
    ==============

    =========================================
    4149) Sum of Subarray Extremum Ratios III
    =========================================

    ============
    Description:
    ============

    You are given an integer array nums.

    For a subarray, let:

        mn be the minimum value of the subarray.
        mx be the maximum value of the subarray.

    The extremum ratio of a subarray is defined as mn / mx, where the division
    is rounded down to the nearest integer. For example, 2 / 5 = 0 and 4 / 4 =
    1.

    Return the sum of the extremum ratios of all subarrays of nums.

    ========================================================
    FUNCTION: long long extremumRatioSum(vector<int>& nums);
    ========================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [2,2,5]

    Output: 4

    Explanation:
    Subarray    Values    Minimum Value    Maximum Value    Extremum Ratio
    nums[0..0]    [2]          2    2    2 / 2 = 1
    nums[0..1]    [2, 2]       2    2    2 / 2 = 1
    nums[0..2]    [2, 2, 5]    2    5    2 / 5 = 0
    nums[1..1]    [2]          2    2    2 / 2 = 1
    nums[1..2]    [2, 5]       2    5    2 / 5 = 0
    nums[2..2]    [5]          5    5    5 / 5 = 1
    The sum of the extremum ratios of all 6 subarrays is 1 + 1 + 0 + 1 + 0 + 1 = 4.


    --- Example 2 ---
    Input: nums = [4,8]
    Output: 2
    Explanation:
    Subarray    Values    Minimum Value    Maximum Value    Extremum Ratio
    nums[0..0]    [4]       4    4    4 / 4 = 1
    nums[0..1]    [4, 8]    4    8    4 / 8 = 0
    nums[1..1]    [8]       8    8    8 / 8 = 1
    The sum of the extremum ratios of all 3 subarrays is 1 + 0 + 1 = 2.


    --- Example 3 ---
    Input: nums = [1]
    Output: 1
    Explanation:
    The only subarray is [1], whose extremum ratio is 1 / 1 = 1. Therefore, the
    answer is 1.


    *** Constraints ***
    1 <= nums.length <= 10^5
    1 <= nums[i] <= 10^9

*/

#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 22.14% */
/* Space Beats: 99.35% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(1) */
class Solution {
public:
    long long extremumRatioSum(vector<int>& nums)
    {
        const int N = nums.size();
        long long result = 0LL;

        int consecutive_equal_elems = 0;

        for (int i = 0; i < N; i++)
        {
            if (i > 0 && nums[i-1] == nums[i])
            {
                ++consecutive_equal_elems;
            }
            else
            {
                consecutive_equal_elems = 1;
            }

            // A subarray ending at index 'i' with ALL equal elements
            result += consecutive_equal_elems;
        }

        return result;
    }
};
