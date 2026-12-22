/*
    ============
    === HARD ===
    ============

    ==================================
    805) Split Array With Same Average
    ==================================

    ============
    Description:
    ============

    You are given an integer array nums.

    You should move each element of nums into one of the two arrays A and B
    such that A and B are non-empty, and average(A) == average(B).

    Return true if it is possible to achieve that and false otherwise.

    =====
    Note: that for an array arr, average(arr) is the sum of all the elements of
          arr over the length of arr. 
    =====

    ========================================================
    FUNCTION: bool splitArraySameAverage(vector<int>& nums);
    ========================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [1,2,3,4,5,6,7,8]
    Output: true
    Explanation: We can split the array into [1,4,5,8] and [2,3,6,7], and both
                 of them have an average of 4.5.

    --- Example 2 ---
    Input: nums = [3,1]
    Output: false


    *** Constraints ***
    1 <= nums.length <= 30
    0 <= nums[i] <= 10^4

*/

#include <cstring>
#include <numeric>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 91.44% */
/* Space Beats: 60.75% */

/* Time  Complexity: O(N * sum) */
/* Space Complexity: O(N)       */
class Solution_Bottom_Up__Tabulation {
public:
    bool splitArraySameAverage(vector<int>& nums)
    {
        const int N = nums.size();

        if (N <= 1)
            return false;

        int sum = 0;
        for (const auto& num: nums)
            sum += num;
        
        vector<int> dp(sum+1, 0);
        dp[nums[0]] = 2;

        for (int i = 1; i < N; i++)
        {
            for (int s = sum - nums[i]; s >= 0; s--)
            {
                if (dp[s])
                    dp[s + nums[i]] |= (dp[s] << 1);
            }
            dp[nums[i]] |= 2;
        }

        for (int len = 1; len < N; len++)
        {
            if ((sum * len) % N == 0 && ((1 << len) & dp[sum * len / N]))
                return true;
        }

        return false;
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 37.37% */
/* Space Beats: 17.53% */

/* Time  Complexity: O(N * sum) */
/* Space Complexity: O(N * sum) */
class Solution_Top_Down_Memoization {
private:
    vector<vector<int>> memo;

public:
    bool splitArraySameAverage(vector<int>& nums)
    {
        const int N = nums.size();

        if (N <= 1)
            return false;

        int sum = accumulate(nums.begin(), nums.end(), 0);

        memo.assign(N, vector<int>(sum + 1, -1));

        for (int len = 1; len < N; len++)
        {
            if ((sum * len) % N != 0)
                continue;

            int target = sum * len / N;
            int mask = solve(0, target, nums);

            if (mask & (1 << len))
                return true;
        }

        return false;
    }

private:
    int solve(int idx, int sum, const vector<int>& nums)
    {
        const int N = nums.size();

        if (idx == N)
            return sum == 0 ? 1 : 0;

        if (memo[idx][sum] != -1)
            return memo[idx][sum];

        memo[idx][sum] = solve(idx + 1, sum, nums);

        if (sum >= nums[idx])
            memo[idx][sum] |= solve(idx + 1, sum - nums[idx], nums) << 1;

        return memo[idx][sum];
    }
};
