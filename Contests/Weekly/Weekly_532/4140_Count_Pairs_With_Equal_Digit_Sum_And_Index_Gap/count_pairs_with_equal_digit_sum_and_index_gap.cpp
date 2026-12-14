/*
    ==============
    === MEDIUM ===
    ==============

    ====================================================
    4140) Count Pairs With Equal Digit Sum and Index Gap
    ====================================================

    ============
    Description:
    ============


    You are given an integer array nums of length n and an integer d.

    A pair of indices (i, j) is valid if:

        0 <= i < j < n
        j - i >= d
        The sum of digits of nums[i] equals the sum of digits of nums[j].

    Return the number of valid pairs.


    =========================================================
    FUNCTION: long long countPairs(vector<int>& nums, int d);
    =========================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [12,21,30,3], d = 1
    Output: 6
    Explanation:
    The digit sums of the elements in nums are [3, 3, 3, 3].
    A pair of indices (i, j) is valid if both elements have the same digit sum
    and j - i >= 1.
    The valid pairs are:
        For i = 0: (0, 1), (0, 2), (0, 3)
        For i = 1: (1, 2), (1, 3)
        For i = 2: (2, 3)
    Therefore, the answer is 6.

    --- Example 2 ---
    Input: nums = [13,23,5,31], d = 2
    Output: 1
    Explanation:
    The digit sums of the elements in nums are [4, 5, 5, 4].
    A pair of indices (i, j) is valid if both elements have the same digit sum
    and j - i >= 2.
    The only valid pair is (0, 3). Therefore, the answer is 1.

    --- Example 3 ---
    Input: nums = [5], d = 1
    Output: 0
    Explanation:
    Since the array contains only one element, no pair of indices (i, j) can
    satisfy 0 <= i < j < n.
    Therefore, the answer is 0.


    *** Constraints ***
    1 <= n == nums.length <= 10^5
    1 <= nums[i] <= 10^9
    1 <= d <= n

*/

#include <unordered_map>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 8.33% */
/* Space Beats: 8.33% */

/* Time  Complexity: O(N * 82) --> O(N) */
/* Space Complexity: O(N * 82) --> O(N) */
class Solution {
public:
    long long countPairs(vector<int>& nums, int d)
    {
        const int N = nums.size();
        
        if (d == N)
            return 0LL;

        vector<vector<int>> dp(N+1, vector<int>(82, 0));
        for (int i = N-1; i >= 0; i--)
        {
            int sum = sum_of_digits(nums[i]);

            dp[i] = dp[i+1];
            ++dp[i][sum];
        }

        long long result = 0LL;
        for (int i = 0; i < N; i++)
        {
            if (i + d >= N)
                break;

            int sum = sum_of_digits(nums[i]);
            
            result += 1LL * (dp[i + d][sum]);
        }

        return result;
    }

private:
    static inline int sum_of_digits(int number)
    {
        int sum = 0;

        while (number > 0)
        {
            sum += number % 10;
            number /= 10;
        }

        return sum;
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 25.00% */
/* Space Beats:  8.33% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution_Simpler {
public:
    long long countPairs(vector<int>& nums, int d)
    {
        const int N = nums.size();
        long long result = 0LL;

        vector<int> digit_sums(N, 0);
        sum(nums, digit_sums);

        unordered_map<int, long long> freq;

        for (int j = 0; j < N; j++)
        {
            if (j - d >= 0)
                ++freq[digit_sums[j - d]];

            result += freq[digit_sums[j]];
        }

        return result;
    }

private:
    vector<int> sum(vector<int>& nums, vector<int>& digit_sums)
    {
        const int N = nums.size();

        for (int i = 0; i < N; i++)
        {
            long long sum = 0LL;

            int number = nums[i];
            while (number > 0)
            {
                sum += number % 10;
                number /= 10;
            }

            digit_sums[i] = sum;
        }

        return digit_sums;
    }
};
