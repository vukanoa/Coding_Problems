/*
    ==============
    === MEDIUM ===
    ==============

    =========================================================================
    3738) Longest Non-Decreasing Subarray After Replacing at Most One Element
    =========================================================================

    ============
    Description:
    ============

    You are given an integer array nums.

    You are allowed to replace at most one element in the array with any other
    integer value of your choice.

    Return the length of the longest non-decreasing subarray that can be
    obtained after performing at most one replacement.

    An array is said to be non-decreasing if each element is greater than or
    equal to its previous one (if it exists).

    =================================================
    FUNCTION: int longestSubarray(vector<int>& nums);
    =================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [1,2,3,1,2]
    Output: 4
    Explanation:
    Replacing nums[3] = 1 with 3 gives the array [1, 2, 3, 3, 2].
    The longest non-decreasing subarray is [1, 2, 3, 3], which has a length of
    4.

    --- Example 2 ---
    Input: nums = [2,2,2,2,2]
    Output: 5
    Explanation:
    All elements in nums are equal, so it is already non-decreasing and the
    entire nums forms a subarray of length 5.


    *** Constraints ***
    1 <= nums.length <= 105
    -10^9 <= nums[i] <= 10^9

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

/* Time  Beats: 88.93% */
/* Space Beats: 94.83% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(1) */
class Solution {
public:
    int longestSubarray(vector<int>& nums)
    {
        const int N = nums.size();
        int longest_len  = 1;
        int previous_len = 0;

        int L = 0;

        while (L < N)
        {
            int R = L;
            while (R + 1 < N && nums[R] <= nums[R + 1])
                ++R;

            int curr_len = R - L + 1;

            longest_len = max(longest_len, min(N, curr_len + 1));

            if (L > 0 && (previous_len == 1 || curr_len == 1 || nums[L - 2] <= nums[L] || nums[L - 1] <= nums[L + 1]))
                longest_len = max(longest_len, previous_len + curr_len);

            previous_len = curr_len;
            L = R + 1;
        }

        return longest_len;
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 66.79% */
/* Space Beats: 61.62% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution_Simpler {
public:
    int longestSubarray(vector<int>& nums)
    {
        const int N = nums.size();

        vector<int> left(N, 1);   // Non-decreasing run ending at i
        vector<int> right(N, 1);  // Non-decreasing run starting at i

        for (int i = 1; i < N; i++)
        {
            if (nums[i - 1] <= nums[i])
                left[i] = left[i - 1] + 1;
        }

        for (int i = N - 2; i >= 0; i--)
        {
            if (nums[i] <= nums[i + 1])
                right[i] = right[i + 1] + 1;
        }

        int result = min(*max_element(left.begin(), left.end()) + 1, N);

        for (int i = 1; i < N - 1; i++)
        {
            if (nums[i - 1] <= nums[i + 1])
                result = max(result, left[i - 1] + 1 + right[i + 1]);
        }

        return result;
    }
};
