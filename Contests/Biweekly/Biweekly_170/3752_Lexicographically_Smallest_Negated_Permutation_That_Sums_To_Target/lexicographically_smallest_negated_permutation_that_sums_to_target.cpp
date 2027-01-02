/*
    ==============
    === MEDIUM ===
    ==============

    ========================================================================
    3752) Lexicographically Smallest Negated Permutation that Sums to Target
    ========================================================================

    ============
    Description:
    ============

    You are given a positive integer n and an integer target.

    Return the lexicographically smallest array of integers of size n such that:

        The sum of its elements equals target.
        The absolute values of its elements form a permutation of size n.

    If no such array exists, return an empty array.

    A permutation of size n is a rearrangement of integers 1, 2, ..., n.

    ======================================================================
    FUNCTION: vector<int> lexSmallestNegatedPerm(int n, long long target);
    ======================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: n = 3, target = 0
    Output: [-3,1,2]
    Explanation:
    The arrays that sum to 0 and whose absolute values form a permutation of
    size 3 are:
        [-3, 1, 2]
        [-3, 2, 1]
        [-2, -1, 3]
        [-2, 3, -1]
        [-1, -2, 3]
        [-1, 3, -2]
        [1, -3, 2]
        [1, 2, -3]
        [2, -3, 1]
        [2, 1, -3]
        [3, -2, -1]
        [3, -1, -2]
    The lexicographically smallest one is [-3, 1, 2].


    --- Example 2 ---
    Input: n = 1, target = 10000000000
    Output: []
    Explanation:
    There are no arrays that sum to 10000000000 and whose absolute values form
    a permutation of size 1. Therefore, the answer is [].


    *** Constraints ***
    1 <= n <= 10^5
    -10^10 <= target <= 10^10
*/

#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 46.24% */
/* Space Beats: 6.45% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
public:
    vector<int> lexSmallestNegatedPerm(int n, long long target)
    {
        vector<int> result;

        long long S = sum_up_to(n);
        if (target < -S || target > S)
            return {};

        vector<int> vec;
        for (int i = n; i >= 1; i--) // can I be negative?
        {
            if (sum_up_to(i-1) - i >= target)
            {
                target += i;
                vec.push_back(-i);
            }   
            else // i must be positive
            {
                target -= i;
                vec.push_back(i);
            }
        }

        if (target != 0)
            return {};

        const int SIZE = vec.size();;

        // Collect all negatives BIGGEST  to smallest
        for (int i = 0; i < SIZE; i++)
        {
            if (vec[i] < 0)
                result.push_back(vec[i]);
        }

        // Collect all positives smallest to BIGGEST
        for (int i = SIZE-1; i >= 0; i--)
        {
            if (vec[i] > 0)
                result.push_back(vec[i]);
        }

        return result;
    }

private:
    long long sum_up_to(long long num)
    {
        return (num) * (num+1) / 2;
    }
};
