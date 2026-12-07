/*
    ============
    === EASY ===
    ============

    =============================
    4134) K-Step Array Simulation
    =============================

    ============
    Description:
    ============

    You are given an integer array nums of length n and an integer k.

    Initially, updated is a copy of nums.

    In each step, updated is modified using nums. For each index i,
    independently apply the following rules:

        + If i > 0 and nums[i] > nums[i - 1], increment updated[i] by 1.
        + If i < n - 1 and nums[i] <= nums[i + 1], decrement updated[i] by 1.

    All updates are performed simultaneously, using only the values from the
    current array nums to determine the changes.

    After computing the updated array for the current step, set nums = updated
    for the next step.

    Return nums after exactly k steps.

    ==============================================================
    FUNCTION: vector<int> simulateArray(vector<int>& nums, int k);
    ==============================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [3,1,2,4,2], k = 1
    Output: [3,0,2,5,2]

    --- Example 2 ---
    Input: nums = [1,1,2,2], k = 2
    Output: [-1,-1,2,2]


    *** Constraints ***
    2 <= n == nums.length <= 100
    1 <= nums[i] <= 100
    1 <= k <= 100

*/

#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 26.67% */
/* Space Beats: 13.33% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
public:
    vector<int> simulateArray(vector<int>& nums, int k)
    {
        const int N = nums.size();
        
        while (k > 0)
        {
            vector<int> updated = nums;
            for (int i = 0; i < N; i++)
            {
                if (i > 0 && nums[i-1] < nums[i])
                    ++updated[i];

                if (i < N-1 && nums[i] <= nums[i+1])
                    --updated[i];
            }

            nums = updated;
            
            // Decrement
            --k;
        }

        return nums;
    }
};
