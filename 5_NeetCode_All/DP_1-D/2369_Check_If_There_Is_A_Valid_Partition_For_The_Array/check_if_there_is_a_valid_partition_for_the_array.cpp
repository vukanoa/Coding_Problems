/*
    ==============
    === MEDIUM ===
    ==============

    =======================================================
    2369) Check if There is a Valid Partition For The Array
    =======================================================

    ============
    Description:
    ============

    You are given a 0-indexed integer array nums. You have to partition the
    array into one or more contiguous subarrays.

    We call a partition of the array valid if each of the obtained subarrays
    satisfies one of the following conditions:

        The subarray consists of exactly 2, equal elements. For example, the subarray [2,2] is good.
        The subarray consists of exactly 3, equal elements. For example, the subarray [4,4,4] is good.
        The subarray consists of exactly 3 consecutive increasing elements,
        that is, the difference between adjacent elements is 1. For example,
        the subarray [3,4,5] is good, but the subarray [1,3,5] is not.

    Return true if the array has at least one valid partition. Otherwise,
    return false.

    =================================================
    FUNCTION: bool validPartition(vector<int>& nums);
    =================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [4,4,4,5,6]
    Output: true
    Explanation: The array can be partitioned into the subarrays [4,4] and
                 [4,5,6].  This partition is valid, so we return true.


    --- Example 2 ---
    Input: nums = [1,1,1,2]
    Output: false
    Explanation: There is no valid partition for this array.


    *** Constraints ***
    2 <= nums.length <= 10^5
    1 <= nums[i] <= 10^6

*/

#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;

class Solution_Top_Down__Memoization__TLEEE {
private:
    static constexpr int MAX_N = 1e5;
    int memo[MAX_N];
    
public:
    bool validPartition(vector<int>& nums)
    {
        const int N = nums.size();

        /* Memset */
        memset(memo, 0xff, sizeof(memo));

        int result = solve(0, nums);
        return result == 1;
    }
    
private:
    int solve(int idx, vector<int>& nums)
    {
        const int N = nums.size();

        if (idx == N)
            return 1;

        if (memo[idx] != -1)
            return memo[idx];

        int one = -1;
        int two = -1;
        int thr = -1;

        int rem_elems = N - idx;
        
        // size=2 
        if (rem_elems >= 2 && nums[idx] == nums[idx+1])
            one = solve(idx+2, nums);

        // size=3
        if (rem_elems >= 3 && nums[idx] == nums[idx+1] && nums[idx+1] == nums[idx+2])
            two = solve(idx+3, nums);

        if (rem_elems >= 3 && (nums[idx] + 1 == nums[idx+1]) && (nums[idx+1] + 1 == nums[idx+2]))
            thr = solve(idx+3, nums);


        return memo[idx] = max( {one, two, thr} );
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    Basic DP problem. Simiar to famous Blind75 problem "Word Break".

*/

/* Time  Beats: 44.97% */
/* Space Beats: 83.56% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution_Bottom_Up__Tabulation {
public:
    bool validPartition(vector<int>& nums)
    {
        const int N = nums.size();

        vector<bool> dp(N+1, false);
        dp[N] = true;

        for (int i = N-1; i >= 0; i--)
        {
            bool one = false;
            bool two = false;
            bool thr = false;

            if ((N - i) >= 2)
                one = nums[i] == nums[i+1] && dp[i+2];

            if ((N - i) >= 3)
                two = nums[i] == nums[i+1] &&
                      nums[i] == nums[i+2] && dp[i+3];

            if ((N - i) >= 3)
                thr = (nums[i] + 1) == nums[i+1] &&
                      (nums[i] + 2) == nums[i+2] && dp[i+3];


            dp[i] = one || two || thr;
        }

        return dp[0];
    }
};
