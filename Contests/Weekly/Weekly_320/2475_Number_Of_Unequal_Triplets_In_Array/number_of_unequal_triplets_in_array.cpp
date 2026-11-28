/*
    ============
    === EASY ===
    ============

    =========================================
    2475) Number of Unequal Triplets in Array
    =========================================

    ============
    Description:
    ============

    You are given a 0-indexed array of positive integers nums. Find the number
    of triplets (i, j, k) that meet the following conditions:

        + 0 <= i < j < k < nums.length

        + nums[i], nums[j], and nums[k] are pairwise distinct.
          + In other words, nums[i] != nums[j], nums[i] != nums[k], and nums[j]
            != nums[k].

    Return the number of triplets that meet the conditions.

    =================================================
    FUNCTION: int unequalTriplets(vector<int>& nums);
    =================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [4,4,2,4,3]
    Output: 3
    Explanation: The following triplets meet the conditions:
    - (0, 2, 4) because 4 != 2 != 3
    - (1, 2, 4) because 4 != 2 != 3
    - (2, 3, 4) because 2 != 4 != 3
    Since there are 3 triplets, we return 3.
    Note that (2, 0, 4) is not a valid triplet because 2 > 0.

    --- Example 2 ---
    Input: nums = [1,1,1,1,1]
    Output: 0
    Explanation: No triplets meet the conditions so we return 0.


    *** Constraints ***
    3 <= nums.length <= 100
    1 <= nums[i] <= 1000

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

/* Time  Beats: 52.53% */
/* Space Beats: 82.87% */

/* Time  Complexity: O(N^3) */
/* Space Complexity: O(1)   */
class Solution_Brute_Force {
public:
    int unequalTriplets(vector<int>& nums)
    {
        const int N = nums.size();
        int result = 0;

        for (int i = 0; i < N; i++)
        {
            for (int j = i+1; j < N; j++)
            {
                for (int k = j+1; k < N; k++)
                {
                    if (nums[i] != nums[j] && nums[i] != nums[k] && nums[j] != nums[k])
                        ++result;
                }
            }
        }

        return result;
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    
    For numbers a, b and c, we can form freq[a] * freq[b] * freq[c]
    unique triplets.

    Say we have 26 distinct numbers (a ... z). For a given number n, the
    number of triplets in which X is the middle element is:

        freq[a] * freq[X] * freq[o] + ... + freq[a] * freq[X] * freq[z] +
        freq[b] * freq[X] * freq[o] + ... + freq[b] * freq[X] * freq[z] +
        ...
        freq[f] * freq[X] * freq[o] + ... + freq[f] * freq[X] * freq[z].


    We can simplify this into:

        left * freq[X] * right

    where left  represents the sum of frequencies of all numbers before X,
    and   right represents the sum of frequencies of all numbers after  X.

    We can maintain both sums as we iterate through the frequency map:

    1. Initially, left = 0 and right = N.
    2. Subtract freq[X] from right to exclude the current number.
    3. Add left * freq[X] * right to result.
    4. Add freq[X] to left before moving to the next number.

    What about the condition 0 <= i < j < k?

    The order in which we encounter the three distinct numbers does not matter.

    What matters is that every combination of three distinct values must be
    counted exactly once, regardless of the indices chosen to represent them.
    By treating each distinct number as the middle element, we guarantee that
    each valid triplet is counted exactly once.

*/

/* Time  Beats: 100.00% */
/* Space Beats:  14.61% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution_Single_Pass {
public:
    int unequalTriplets(vector<int>& nums)
    {
        const int N = nums.size();

        unordered_map<int, int> freq;
        for (const int& num : nums)
            ++freq[num];

        int result = 0;

        int left  = 0;
        int right = N;

        for (auto [num, frequency] : freq)
        {
            right -= frequency;

            result += left * frequency * right;

            left += frequency;
        }

        return result;
    }
};
