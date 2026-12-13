/*
    ============
    === EASY ===
    ============

    ======================================
    3736) Minimum Moves to Equal Array III
    ======================================

    ============
    Description:
    ============

    You are given an integer array nums.

    In one move, you may increase the value of any single element nums[i] by 1.

    Return the minimum total number of moves required so that all elements in
    nums become equal.

    ==========================================
    FUNCTION: int minMoves(vector<int>& nums);
    ==========================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [2,1,3]
    Output: 3
    Explanation:
    To make all elements equal:
        Increase nums[0] = 2 by 1 to make it 3.
        Increase nums[1] = 1 by 1 to make it 2.
        Increase the updated nums[1] = 2 by 1 to make it 3.
    Now, all elements of nums are equal to 3. The minimum total moves is 3.


    --- Example 2 ---
    Input: nums = [4,4,5]
    Output: 2
    Explanation:
    To make all elements equal:
        Increase nums[0] = 4 by 1 to make it 5.
        Increase nums[1] = 4 by 1 to make it 5.
    Now, all elements of nums are equal to 5. The minimum total moves is 2.


    *** Constraints ***
    1 <= nums.length <= 100
    1 <= nums[i] <= 100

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

/* Time  Beats: 100.00% */
/* Space Beats:  56.38% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(1) */
class Solution {
public:
    int minMoves(vector<int>& nums)
    {
        int max_elem = *max_element(nums.begin(), nums.end());

        int result = 0;
        for (const auto& num : nums)
            result += max_elem - num;

        return result;
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    Single Pass.

*/

/* Time  Beats: 100.00% */
/* Space Beats:  45.60% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(1) */
class Solution_Single_Pass {
public:
    int minMoves(vector<int>& nums)
    {
        const int N = nums.size();

        int max_elem = 0;
        int sum      = 0;
        for (int i = 0; i < N; i++)
        {
            max_elem = max(max_elem, nums[i]);

            sum += nums[i];
        }

        return N * max_elem - sum;
    }
};
