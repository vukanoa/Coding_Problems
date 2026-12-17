/*
    ==============
    === MEDIUM ===
    ==============

    ====================================================================
    3872) Longest Arithmetic Sequence After Changing At Most One Element
    ====================================================================

    ============
    Description:
    ============

    You are given an integer array nums.

    A subarray is arithmetic if the difference between consecutive elements in
    the subarray is constant.

    You can replace at most one element in nums with any integer. Then, you
    select an arithmetic subarray from nums.

    Return an integer denoting the maximum length of the arithmetic subarray
    you can select.

    ===================================================
    FUNCTION: int longestArithmetic(vector<int>& nums);
    ===================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [9,7,5,10,1]
    Output: 5
    Explanation:
        Replace nums[3] = 10 with 3. The array becomes [9, 7, 5, 3, 1].
        Select the subarray [9, 7, 5, 3, 1], which is arithmetic because
        consecutive elements have a common difference of -2.


    --- Example 2 ---
    Input: nums = [1,2,6,7]
    Output: 3
    Explanation:
        Replace nums[0] = 1 with -2. The array becomes [-2, 2, 6, 7].
        Select the subarray [-2, 2, 6, 7], which is arithmetic because
        consecutive elements have a common difference of 4.



    *** Constraints ***
    4 <= nums.length <= 10^5
    1 <= nums[i] <= 10^5

*/

#include <algorithm>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 40.00% */
/* Space Beats: 35.83% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
public:
    int longestArithmetic(vector<int>& nums)
    {
        const int N = nums.size();
        int result = 1;

        vector<int> consecutive_to  (N, 1);
        vector<int> consecutive_from(N, 1);

        // Longest arithmetic subarray ENDING at i
        for (int i = 1; i < N; i++)
        {
            if (i >= 2 && nums[i] - nums[i-1] == nums[i-1] - nums[i-2])
                consecutive_to[i] = 1 + consecutive_to[i-1];
            else
                consecutive_to[i] = 2;
        }

        // Longest arithmetic subarray STARTING at i
        for (int i = N-2; i >= 0; i--)
        {
            if (i <= N-3 && nums[i+1] - nums[i] == nums[i+2] - nums[i+1]) 
                consecutive_from[i] = 1 + consecutive_from[i+1];
            else
                consecutive_from[i] = 2;
        }

        result = *max_element(consecutive_to.begin(), consecutive_to.end());

        for (int i = 0; i < N; i++)
        {
            if (i >= 1)
                result = max(result, consecutive_to[i-1] + 1);

            if (i <= N-2)
                result = max(result, consecutive_from[i+1] + 1);

            /* Connect both sides */
            if (i >= 1 && i <= N-2 && (nums[i+1] - nums[i-1]) % 2 == 0)
            {
                int diff = (nums[i+1] - nums[i-1]) / 2;

                int L = (i >= 2   && nums[i-1] - nums[i-2] == diff) ?   consecutive_to[i-1] : 1;
                int R = (i <= N-3 && nums[i+2] - nums[i+1] == diff) ? consecutive_from[i+1] : 1;

                result = max(result, L + 1 + R);
            }
        }

        return min(result, N);
    }
};
