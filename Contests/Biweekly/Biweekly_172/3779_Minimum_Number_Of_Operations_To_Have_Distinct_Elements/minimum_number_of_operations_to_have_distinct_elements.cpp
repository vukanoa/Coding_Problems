/*
    ==============
    === MEDIUM ===
    ==============

    ============================================================
    3779) Minimum Number of Operations to Have Distinct Elements
    ============================================================

    ============
    Description:
    ============

    You are given an integer array nums.

    In one operation, you remove the first three elements of the current array.
    If there are fewer than three elements remaining, all remaining elements
    are removed.

    Repeat this operation until the array is empty or contains no duplicate
    values.

    Return an integer denoting the number of operations required.

    ===============================================
    FUNCTION: int minOperations(vector<int>& nums);
    ===============================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [3,8,3,6,5,8]
    Output: 1
    Explanation:
    In the first operation, we remove the first three elements. The remaining
    elements [6, 5, 8] are all distinct, so we stop. Only one operation is
    needed.

    --- Example 2 ---
    Input: nums = [2,2]
    Output: 1
    Explanation:
    After one operation, the array becomes empty, which meets the stopping
    condition.

    --- Example 3 ---
    Input: nums = [4,3,5,1,2]
    Output: 0
    Explanation:
    All elements in the array are distinct, therefore no operations are needed.


    *** Constraints ***
    1 <= nums.length <= 10^5
    1 <= nums[i] <= 10^5

*/

#include <unordered_set>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 59.56% */
/* Space Beats: 92.35% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
public:
    int minOperations(vector<int>& nums)
    {
        const int N = nums.size();

        unordered_set<int> uset;

        for(int i = N-1; i >= 0; i--)
        {
            if (uset.count(nums[i]))
                return (i + 3) / 3;

            uset.insert(nums[i]);
        }

        return 0;
    }
};
