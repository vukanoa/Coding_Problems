/*
    ==============
    === MEDIUM ===
    ==============

    ===================================================
    4141) Longest Subsequence With Prime Differences II
    ===================================================

    ============
    Description:
    ============

    You are given an integer array nums.

    A subsequence of nums is called good if the absolute difference between
    every pair of adjacent elements in the subsequence is a prime number.

    In other words, if a subsequence is [nums[i1], nums[i2], ..., nums[ik]],
    where i1 < i2 < ... < ik, then abs(nums[ij] - nums[ij-1]) must be prime for
    every 2 <= j <= k.

    A subsequence consisting of a single element is always considered good.

    Return the length of the longest good subsequence of nums.

    =====
    Note: Here, abs(x - y) represents the absolute difference between x and y. 
    =====

    ========================================================
    FUNCTION: int longestGoodSubsequence(vector<int>& nums);
    ========================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [1,4,6,10]
    Output: 3
    Explanation:
        One of the longest good subsequences of nums is [1, 4, 6].
        The absolute differences between adjacent elements are abs(4 - 1) = 3
        and abs(6 - 4) = 2. Both 3 and 2 are prime numbers.
        Thus, the answer is 3.

    --- Example 2 ---
    Input: nums = [1,4,10,9,6]
    Output: 4
    Explanation:
        One of the longest good subsequences of nums is [1, 4, 9, 6].
        The absolute differences between adjacent elements are abs(4 - 1) = 3,
        abs(9 - 4) = 5 and abs(6 - 9) = 3. All of them are prime numbers.
        Thus, the answer is 4.


    *** Constraints ***
    2 <= nums.length <= 1000
    1 <= nums[i] <= 10^7

*/

#include <algorithm>
#include <bitset>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    You'll get TLE if you use FINAL_NUM=1e7 with this implementation of sieve.
    But why if those ARE the Constriants?

    Because TLE is evaluated on ALL of the Testcases cumulatively. That is, it
    can pass a single Testcase with 10^7 difference, but it CANONT pass ALL of
    the Testcases.

    It doesn't seem logical at first since max_diff can also be ~10^7 if the
    minimum element is 1 and MAXIMUM element is 10^7.

    But why, then, does that one passes and hard-coding 10^7 does NOT?
    Because MANY Testcases have some small amount max_diff, say 100.

    Therefore, in those Testcases, we'll be initialize a is_prime vector with
    only those 100 elements, where is we use the hardcoded value, we'll be
    having 10^7 for EACH TESTCASE IRRESPECTIVE OF THE ELEMENTS!

    That is what ultimately gives a TLE.

    (Check out the 2nd Solution in this file as well, as it uses a bitset to
     overcome this problem and it initializes it ONCE PER ALL TESTSCASES!)

*/

/* Time  Beats: 68.42% */
/* Space Beats: 73.68% */

/* Time  Complexity: O(max_diff * log(log(max_diff))  +  N^2) */
/* Space Complexity: O(max_diff                       +  N  ) */
class Solution_Max_Diff_Sieve {
private:
    vector<bool> is_prime;
    
public:
    int longestGoodSubsequence(vector<int>& nums)
    {
        const int N = nums.size();

        int max_diff = *max_element(nums.begin(), nums.end()) -
                       *min_element(nums.begin(), nums.end());
        initialize_sieve(max_diff);

        vector<int> dp(N+1, 1);
        dp[N] = 0;

        for (int i = N-2; i >= 0; i--)
        {
            for (int j = i+1; j < N; j++)
            {
                int diff = abs(nums[i] - nums[j]);
                
                if (is_prime[diff])
                    dp[i] = max(dp[i], dp[j] + 1);
            }
        }

        return *max_element(begin(dp), end(dp));
    }

private:
    void initialize_sieve(int FINAL_NUM)
    {
        is_prime.assign(FINAL_NUM+1, true);
        is_prime[0] = false;
        is_prime[1] = false;
        
        for (int num = 2; num * num <= FINAL_NUM; num++)
        {
            if ( ! is_prime[num])
                continue;
            
            for (int j = num * num; j <= FINAL_NUM; j += num)
                is_prime[j] = false;
        }
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    This one is MUUUUUUCH faster since the Sieve is initialized ONCE per ALL
    the Testcases and we, additionally, do not have to worry about max_diff,
    instead we can directly use the Constraint values.

*/

/* Time  Beats: 100.00% */
/* Space Beats: 100.00% */

/* Time  Complexity: O(FINAL_NUM * log(log(FINAL_NUM))  +  N^2) */
/* Space Complexity: O(FINAL_NUM                        +  N  ) */

/* Precompute Primes (Sieve of Eratosthenes). It's Global, initialized ONCE */
static constexpr int FINAL_NUM = 1e7;
bitset<FINAL_NUM + 1> is_prime; // Uses exactly (FINAL_NUM + 1) bits, NOT Bytes

int init = [] {
    is_prime.set(); // Set all bits to 1 (true)

    is_prime[0] = false;
    is_prime[1] = false;

    for (int num = 2; num * num <= FINAL_NUM; num++)
    {
        if ( ! is_prime[num])
            continue;

        for (int j = num * num; j <= FINAL_NUM; j += num)
            is_prime[j] = false;
    }

    return 0;
}();

class Solution {
public:
    int longestGoodSubsequence(vector<int>& nums)
    {
        const int N = nums.size();
        vector<int> dp(N, 1);

        for (int i = N-2; i >= 0; i--)
        {
            for (int j = i+1; j < N; j++)
            {
                int diff = abs(nums[i] - nums[j]);

                if (is_prime[diff])
                    dp[i] = max(dp[i], dp[j] + 1);
            }
        }

        return *max_element(begin(dp), end(dp));
    }
};
