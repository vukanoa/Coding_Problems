/*
    ==============
    === MEDIUM ===
    ==============

    ========================================================
    3780) Maximum Number of Three Numbers Divisible by Three
    ========================================================

    ============
    Description:
    ============

    You are given an integer array nums.

    Your task is to choose exactly three integers from nums such that their sum
    is divisible by three.

    Return the maximum possible sum of such a triplet. If no such triplet
    exists, return 0.

    ============================================
    FUNCTION: int maximumSum(vector<int>& nums);
    ============================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [4,2,3,1]
    Output: 9
    Explanation:
    The valid triplets whose sum is divisible by 3 are:
        (4, 2, 3) with a sum of 4 + 2 + 3 = 9.
        (2, 3, 1) with a sum of 2 + 3 + 1 = 6.
    Thus, the answer is 9.


    --- Example 2 ---
    Input: nums = [2,1,5]
    Output: 0
    Explanation:
    No triplet forms a sum divisible by 3, so the answer is 0.


    *** Constraints ***
    3 <= nums.length <= 10^5
    1 <= nums[i] <= 10^5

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

/* Time  Beats: 52.00% */
/* Space Beats: 40.00% */

/* Time  Complexity: O(N * logN) */
/* Space Complexity: O(N)        */
class Solution {
public:
    int maximumSum(vector<int>& nums)
    {
        // Vectors to store numbers based on their remainder
        vector<int> rem0;
        vector<int> rem1;
        vector<int> rem2;

        for (const int& num : nums)
        {
            if (num % 3 == 0)
            {
                rem0.push_back(num);
            }
            else if (num % 3 == 1)
            {
                rem1.push_back(num);
            }
            else // if (num % 3 == 2)
            {
                rem2.push_back(num);
            }
        }

        // Sort DESCENDING to access largest numbers easily
        sort(rem0.begin(), rem0.end(), greater<int>());
        sort(rem1.begin(), rem1.end(), greater<int>());
        sort(rem2.begin(), rem2.end(), greater<int>());

        int result = 0;

        // Case 1: Three numbers with remainder 0
        if (rem0.size() >= 3)
            result = max(result, rem0[0] + rem0[1] + rem0[2]);

        // Case 2: Three numbers with remainder 1
        if (rem1.size() >= 3)
            result = max(result, rem1[0] + rem1[1] + rem1[2]);

        // Case 3: Three numbers with remainder 2
        if (rem2.size() >= 3)
            result = max(result, rem2[0] + rem2[1] + rem2[2]);

        // Case 4: One from each remainder group (0, 1, 2)
        if ( ! rem0.empty() && ! rem1.empty() && ! rem2.empty())
            result = max(result, rem0[0] + rem1[0] + rem2[0]);

        return result;
    }
};
