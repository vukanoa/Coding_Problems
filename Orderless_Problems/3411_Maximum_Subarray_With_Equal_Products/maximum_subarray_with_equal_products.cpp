/*
    ============
    === EASY ===
    ============

    ==========================================
    3411) Maximum Subarray With Equal Products
    ==========================================

    ============
    Description:
    ============

    You are given an array of positive integers nums.

    An array arr is called product equivalent if prod(arr) == lcm(arr) *
    gcd(arr), where:

        prod(arr) is the product of all elements of arr.

        gcd(arr) is the GCD of all elements of arr.

        lcm(arr) is the LCM of all elements of arr.

    Return the length of the longest product equivalent subarray of nums.

    A subarray is a contiguous non-empty sequence of elements within an array.

    The term gcd(a, b) denotes the greatest common divisor of a and b.

    The term lcm(a, b) denotes the least common multiple of a and b.

    ===========================================
    FUNCTION: int maxLength(vector<int>& nums);
    ===========================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [1,2,1,2,1,1,1]
    Output: 5
    Explanation: The longest product equivalent subarray is [1, 2, 1, 1, 1],
                 where prod([1, 2, 1, 1, 1]) = 2, gcd([1, 2, 1, 1, 1]) = 1,
                 and lcm([1, 2, 1, 1, 1]) = 2.

    --- Example 2 ---
    Input: nums = [2,3,4,5,6]
    Output: 3
    Explanation: The longest product equivalent subarray is [3, 4, 5].


    --- Example 3 ---
    Input: nums = [1,2,3,1,4,5,1]
    Output: 5


    *** Constraints ***
    2 <= nums.length <= 100
    1 <= nums[i] <= 10

*/

#include <numeric>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    There is no better Solution than than a simple Brute Force here.

*/

/* Time  Beats: 50.16% */
/* Space Beats: 73.31% */

/* Time  Complexity: O(N^2) */
/* Space Complexity: O(1)   */
class Solution {
public:
    int maxLength(vector<int>& nums)
    {
        const int N = nums.size();

        int result = 0;
        for (int start = 0; start < N; start++)
        {
             unsigned long long product = 1LL; // "neutral" element for Multiplication

             int curr_GCD = nums[start];
             int curr_LCM = nums[start];

             int max_LCM = 1e9;

             for (int end = start; end < N; end++)
             {
                product *= 1ULL * nums[end];

                curr_GCD = my_gcd(curr_GCD, nums[end]);
                curr_LCM = my_lcm(curr_LCM, nums[end]);

                if (product == 1ULL * curr_GCD * curr_LCM)
                    result = max(result, end - start + 1);
             }
        }

        return result;
    }

private:
    int my_gcd(int a, int b)
    {
        return b == 0 ? a : my_gcd(b, a % b);
    }

    int my_lcm(int a, int b)
    {
        return (a / my_gcd(a, b)) * b;
    }
};
