/*
    ==============
    === MEDIUM ===
    ==============

    ============================================
    1144) Increase Elements to Make Array Zigzag
    ============================================

    ============
    Description:
    ============

    Given an array nums of integers, a move consists of choosing any element
    and decreasing it by 1.

    An array A is a zigzag array if either:

        + Every even-indexed element is greater than adjacent elements, ie.
          A[0] > A[1] < A[2] > A[3] < A[4] > ...

        + OR, every odd-indexed element is greater than adjacent elements, ie.
          A[0] < A[1] > A[2] < A[3] > A[4] < ...

    Return the minimum number of moves to transform the given array nums into a
    zigzag array.

    ===================================================
    FUNCTION: int movesToMakeZigzag(vector<int>& nums);
    ===================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [1,2,3]
    Output: 2
    Explanation: We can decrease 2 to 0 or 3 to 1.

    --- Example 2 ---
    Input: nums = [9,6,1,6,2]
    Output: 4


    *** Constraints ***
    1 <= nums.length <= 1000
    1 <= nums[i] <= 1000

*/

#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 100.00% */
/* Space Beats:  14.08% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
public:
    int movesToMakeZigzag(vector<int>& nums)
    {
        const int N = nums.size();
        int result = 0;
        
        vector<int> one = nums;
        vector<int> two = nums;

        int count_even = 0;
        for (int i = 0; i < N; i += 2)
        {
            if (i-1 >= 0)
            {
                while (one[i-1] >= one[i])
                {
                    ++count_even;
                    --one[i-1];
                }
            }

            if (i+1 < N)
            {
                while (one[i] <= one[i+1])
                {
                    ++count_even;
                    --one[i+1];
                }
            }
        }
        
        int count_odd = 0;
        for (int i = 1; i < N; i += 2)
        {
            if (i-1 >= 0)
            {
                while (two[i-1] >= two[i])
                {
                    ++count_odd;
                    --two[i-1];
                }
            }

            if (i+1 < N)
            {
                while (two[i] <= two[i+1])
                {
                    ++count_odd;
                    --two[i+1];
                }
            }
        }

        return min(count_even, count_odd);
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 100.00% */
/* Space Beats:  65.49% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(1) */
class Solution_Simple_and_Better_SPace_Complexity {
public:
    int movesToMakeZigzag(vector<int>& nums)
    {
        const int N = nums.size();
        int result[2] = {0, 0};

        int left;
        int right;
        for (int i = 0; i < N; i++)
        {
            left  = i-1 >= 0 ? nums[i-1] : 1001;
            right = i+1 <  N ? nums[i+1] : 1001;

            result[i % 2] += max(0, nums[i] - min(left, right) + 1);
        }

        return min(result[0], result[1]);
    }
};
