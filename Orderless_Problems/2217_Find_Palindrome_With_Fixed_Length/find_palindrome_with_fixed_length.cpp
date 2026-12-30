/*
    ==============
    === MEDIUM ===
    ==============

    =======================================
    2217) Find Palindrome with Fixed Length
    =======================================

    ============
    Description:
    ============

    Given an integer array queries and a positive integer intLength, return an
    array answer where answer[i] is either the queries[i]th smallest positive
    palindrome of length intLength or -1 if no such palindrome exists.

    A palindrome is a number that reads the same backwards and forwards.
    Palindromes cannot have leading zeros.

    ===============================================================================
    FUNCTION: vector<long long> kthPalindrome(vector<int>& queries, int intLength);
    ===============================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: queries = [1,2,3,4,5,90], intLength = 3
    Output: [101,111,121,131,141,999]
    Explanation:
    The first few palindromes of length 3 are:
    101, 111, 121, 131, 141, 151, 161, 171, 181, 191, 202, ...
    The 90th palindrome of length 3 is 999.

    --- Example 2 ---
    Input: queries = [2,4,6], intLength = 4
    Output: [1111,1331,1551]
    Explanation:
    The first six palindromes of length 4 are:
    1001, 1111, 1221, 1331, 1441, and 1551.


    *** Constraints ***
    1 <= queries.length <= 5 * 10^4
    1 <= queries[i] <= 10^9
    1 <= intLength <= 15

*/

#include <cmath>
#include <vector>
using namespace std;


/*
    ------------
    --- IDEA ---
    ------------

    Every palindrome is has (intLength + 1 / 2) elements that are a MIRROR,
    that means only the first (intLength + 1) / 2 characters matter.

    The remaining characters are just a reflection, i.e. "MIRROR image".


    Let's say intLength == 7. In that case we consider only 4 characters.
        + The minimum number is 1000, and
        + The maximum number is 9999

    Therefore, we can have:

        (9999 - 1000 + 1) == 9000

    palindromes. To find out the exact palindrome, we:

        + add a (q-1) to the minimum number,
        + reverse, and
        + concatenate

    For example:

        query[i] = 8765,

    the base number is:

        (1000 + 8765 - 1) == 9764.

    Concatenating it with 679, we get 9764679 as the result.

*/

/* Time  Beats: 80.19% */
/* Space Beats: 49.06% */

/* Time  Complexity: O(Q * log10(MAX(queries)) + Q * log10(max_palindrome)) */
/* Space Complexity: O(Q)                                                   */
class Solution {
public:
    vector<long long> kthPalindrome(vector<int>& queries, int intLength)
    {
        vector<long long> result;

        long long start = pow(10, (intLength + 1) / 2 - 1);
        long long end   = pow(10, (intLength + 1) / 2);

        long long mul   = pow(10, intLength / 2);

        for (const int& query : queries)
        {
            if (start + query > end)
                result.push_back(-1);
            else
                result.push_back((start + query - 1) * mul + reverse(start + query - 1, intLength % 2));
        }

        return result;
    }

private:
    int reverse(long long num, bool skip)
    {
        long long result = 0LL;

        if (skip)
            num /= 10;

        while (num > 0)
        {
            int digit = num % 10;
            result = result * 10 + digit;

            num /= 10;
        }

        return result;
    }
};
