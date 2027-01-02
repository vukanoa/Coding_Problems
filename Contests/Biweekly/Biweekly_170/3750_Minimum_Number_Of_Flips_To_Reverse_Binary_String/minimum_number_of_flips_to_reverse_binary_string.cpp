/*
    ============
    === EASY ===
    ============

    ======================================================
    3750) Minimum Number of Flips to Reverse Binary String
    ======================================================

    ============
    Description:
    ============

    You are given a positive integer n.

    Let s be the binary representation of n without leading zeros.

    The reverse of a binary string s is obtained by writing the characters of s
    in the opposite order.

    You may flip any bit in s (change 0 → 1 or 1 → 0). Each flip affects
    exactly one bit.

    Return the minimum number of flips required to make s equal to the reverse
    of its original form.

    ==================================
    FUNCTION: int minimumFlips(int n);
    ==================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: n = 7
    Output: 0
    Explanation:
    The binary representation of 7 is "111". Its reverse is also "111", which
    is the same. Hence, no flips are needed.

    --- Example 2 ---
    Input: n = 10
    Output: 4
    Explanation:
    The binary representation of 10 is "1010". Its reverse is "0101". All four
    bits must be flipped to make them equal. Thus, the minimum number of flips
    required is 4.


    *** Constraints ***
    1 <= n <= 10^9

*/

#include <algorithm>
#include <sstream>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 24.25% */
/* Space Beats:  8.96% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(1) */
class Solution {
public:
    int minimumFlips(int n)
    {
        int result = 0;
        
        ostringstream out;

        for (int ith_bit = 31; ith_bit >= 0; ith_bit--)
        {
            if (n & (1 << ith_bit))
                out << 1;
            else
                out << 0;
        }
        string bin_str = out.str();

        string str = bin_str.substr(bin_str.find('1'));
        string rev = str;
        reverse(rev.begin(), rev.end());

        for (unsigned i = 0; i < str.size(); i++)
        {
            if (str[i] != rev[i])
                ++result;
        }

        return result;
    }
};
