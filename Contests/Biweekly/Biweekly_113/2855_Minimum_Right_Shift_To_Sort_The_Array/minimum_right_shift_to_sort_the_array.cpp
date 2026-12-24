/*
    ============
    === EASY ===
    ============

    ============================================
    2855) Minimum Right Shifts to Sort the Array
    ============================================

    ============
    Description:
    ============

    You are given a 0-indexed array nums of length n containing distinct
    positive integers. Return the minimum number of right shifts required to
    sort nums and -1 if this is not possible.

    A right shift is defined as shifting the element at index i to index (i +
    1) % n, for all indices.

    ====================================================
    FUNCTION: int minimumRightShifts(vector<int>& nums);
    ====================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [3,4,5,1,2]
    Output: 2
    Explanation: 
    After the first right shift, nums = [2,3,4,5,1].
    After the second right shift, nums = [1,2,3,4,5].
    Now nums is sorted; therefore the answer is 2.

    --- Example 2 ---
    Input: nums = [1,3,5]
    Output: 0
    Explanation: nums is already sorted therefore, the answer is 0.

    --- Example 3 ---
    Input: nums = [2,1,4]
    Output: -1
    Explanation: It's impossible to sort the array using right shifts.


    *** Constraints ***
    1 <= nums.length <= 100
    1 <= nums[i] <= 100
    nums contains distinct integers.

*/

#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 5.16% */
/* Space Beats: 6.45% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
public:
    int minimumRightShifts(vector<int>& nums)
    {
        const int N = nums.size();
        nums.insert(nums.end(), nums.begin(), nums.end());
        
        for (int start = 0; start < N; start++)
        {
            int i = start;
            int count = 1;
            while (i < 2*N-1)
            {
                if (nums[i] < nums[i+1])
                    ++count;
                else
                    break;

                ++i;
            }

            if (count == N)
                return (N - start) % N;
        }

        return -1;
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 100.00% */
/* Space Beats:  26.45% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(1) */
class Solution_2 {
public:
    int minimumRightShifts(vector<int>& nums)
    {
        const int N = nums.size();

        int i = 0;
        while (i+1 < N && nums[i] < nums[i+1])
            ++i;

        if (i == N-1)
            return 0;

        ++i;
        int pivot_idx = i;

        while (i+1 < N && nums[i] < nums[i+1])
            ++i;

        if (i != N-1)
            return -1;

        if (nums[N-1] < nums[0])
            return N - pivot_idx;

        return -1;
    }
};
