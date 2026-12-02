/*
    ==============
    === MEDIUM ===
    ==============

    ================================
    2384) Largest Palindromic Number
    ================================

    ============
    Description:
    ============


    You are given a string num consisting of digits only.

    Return the largest palindromic integer (in the form of a string) that can
    be formed using digits taken from num. It should not contain leading
    zeroes.

    =====
    Note: You do not need to use all the digits of num, but you must use at
          least one digit. 

          The digits can be reordered.
    =====

    ================================================
    FUNCTION: string largestPalindromic(string num);
    ================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: num = "444947137"
    Output: "7449447"
    Explanation: 
    Use the digits "4449477" from "444947137" to form the palindromic integer
    "7449447". It can be shown that "7449447" is the largest palindromic
    integer that can be formed.

    --- Example 2 ---
    Input: num = "00009"
    Output: "9"
    Explanation: 
    It can be shown that "9" is the largest palindromic integer that can be
    formed. Note that the integer returned should not contain leading zeroes.


    *** Constraints ***
    1 <= num.length <= 10^5
    num consists of digits.

*/

#include <algorithm>
#include <string>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 95.71% */
/* Space Beats: 25.24% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
public:
    string largestPalindromic(string num)
    {
        const int N = num.size();
        string result;
        result.reserve(N); // It certainly will NOT be more than N digits
        
        int freq[10] = {};
        for (const char& chr : num)
            ++freq[chr - '0'];

        string left;
        left.reserve(N);

        for (char chr_digit = '9'; chr_digit >= '0'; chr_digit--)
        {
            if (freq[chr_digit - '0'] > 1)
            {
                if (chr_digit > '0' || (chr_digit == '0' &&  ! left.empty()))
                {
                    left += string(freq[chr_digit - '0'] / 2, chr_digit);

                    if (freq[chr_digit - '0'] & 1) // ODD freq
                        freq[chr_digit - '0'] = 1;
                    else
                        freq[chr_digit - '0'] = 0;
                }
            }
        }

        string right = left;
        reverse(right.begin(), right.end());

        char middle_chr = 'A';

        for (char chr_digit = '9'; chr_digit >= '0'; chr_digit--)
        {
            if (freq[chr_digit - '0'] & 1)
            {
                middle_chr = chr_digit;
                break;
            }
        }
        
        if (isdigit(middle_chr))
            result = left + middle_chr + right;
        else
            result = left + right;

        return result.empty() ? "0" : result;
    }
};
