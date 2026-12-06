/*
    ==============
    === MEDIUM ===
    ==============

    ====================================
    4132) Valid Prefix Sum Rearrangement
    ====================================

    ============
    Description:
    ============

    You are given an integer array nums and an integer k.

    A rearrangement of nums is called valid if no prefix sum is equal to k.

    Return any valid rearrangement of nums. If no valid rearrangement exists,
    return an empty array.

    =====================================================================
    FUNCTION: vector<int> rearrangeArray(vector<int>& nums, long long k);
    =====================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [3,1,4,2], k = 5
    Output: [1,2,3,4]
    Explanation:
        One of the valid rearrangements of nums is [1, 2, 3, 4].
        The prefix sums for this arrangement are 1, 3, 6, and 10, none of which
        are equal to k = 5.


    --- Example 2 ---
    Input: nums = [1,2,3], k = 6
    Output: []
    Explanation:
        The sum of all elements of nums is 6, so the prefix sum of the entire
        array is always 6 regardless of the rearrangement.
        Therefore, no valid rearrangement exists, so the answer is an empty array.


    *** Constraints ***
    1 <= nums.length <= 10^5
    1 <= nums[i] <= 10^9
    1 <= k <= 10^14

*/

#include <algorithm>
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
/* Space Beats: 100.100% */

/* Time  Complexity: O(N * logN) */
/* Space Complexity: O(logN)     */
class Solution {
public:
    vector<int> rearrangeArray(vector<int>& nums, long long k)
    {
        const int N = nums.size();

        long long sum = accumulate(nums.begin(), nums.end(), 0LL);
        if (sum == k)
            return {};

        long long prefix_sum = 0LL;

        /* Sort in ASCENDING order */
        sort(nums.begin(), nums.end());

        for (int i = 0; i < N; i++)
        {
            prefix_sum += nums[i];

            if (prefix_sum == k)
            {
                if (nums[i] < nums[N-1])
                {
                    prefix_sum -= nums[i];
                    swap(nums[i], nums[N-1]);
                    prefix_sum += nums[i];
                }
                else
                {
                    int j = i-1;

                    while (j >= 0 && nums[j] == nums[i])
                        j--;

                    if (j == -1)
                        return {};
                    
                    prefix_sum -= nums[j];
                    swap(nums[j], nums[N-1]);
                    prefix_sum += nums[j];
                }
            }
        }

        return nums;
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 100.00% */
/* Space Beats: 100.00% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(1) */
class Solution_Linear {
public:
    vector<int> rearrangeArray(vector<int>& nums, long long k)
    {
        const int N = nums.size();

        int min_idx = 0;
        for (int i = 1; i < N; i++)
        {
            if (nums[i] < nums[min_idx])
                min_idx = i;
        }
        swap(nums[0], nums[min_idx]);


        int max_idx = 0;
        for (int i = 1; i < N; i++)
        {
            if (nums[i] > nums[max_idx])
                max_idx = i;
        }
        swap(nums[N - 1], nums[max_idx]);


        long long prefix_sum = 0LL;
        for (int i = 0; i < N; i++)
        {
            prefix_sum += nums[i];

            if (prefix_sum == k)
            {
                if (i == N-1 || nums[0] == nums[N-1])
                    return {};

                if (nums[i] < nums[N-1])
                    swap(nums[i], nums[N-1]);
                else
                    swap(nums[0], nums[N-1]);

                break;
            }
        }

        return nums;
    }
};
