/*
    ==============
    === MEDIUM ===
    ==============

    =========================================================
    2232) Minimize Result by Adding Parentheses to Expression
    =========================================================

    ============
    Description:
    ============

    You are given a 0-indexed string expression of the form "<num1>+<num2>"
    where <num1> and <num2> represent positive integers.

    Add a pair of parentheses to expression such that after the addition of
    parentheses, expression is a valid mathematical expression and evaluates to
    the smallest possible value. The left parenthesis must be added to the left
    of '+' and the right parenthesis must be added to the right of '+'.

    Return expression after adding a pair of parentheses such that expression
    evaluates to the smallest possible value. If there are multiple answers
    that yield the same result, return any of them.

    The input has been generated such that the original value of expression,
    and the value of expression after adding any pair of parentheses that meets
    the requirements fits within a signed 32-bit integer.

    ===================================================
    FUNCTION: string minimizeResult(string expression);
    ===================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: expression = "247+38"
    Output: "2(47+38)"
    Explanation: The expression evaluates to 2 * (47 + 38) = 2 * 85 = 170.
    Note that "2(4)7+38" is invalid because the right parenthesis must be to the right of the '+'.
    It can be shown that 170 is the smallest possible value.

    --- Example 2 ---
    Input: expression = "12+34"
    Output: "1(2+3)4"
    Explanation: The expression evaluates to 1 * (2 + 3) * 4 = 1 * 5 * 4 = 20.

    --- Example 3 ---
    Input: expression = "999+999"
    Output: "(999+999)"
    Explanation: The expression evaluates to 999 + 999 = 1998.


    *** Constraints ***
    3 <= expression.length <= 10
    expression consists of digits from '1' to '9' and '+'.
    expression starts and ends with digits.
    expression contains exactly one '+'.
    The original value of expression, and the value of expression after adding
    any pair of parentheses that meets the requirements fits within a signed
    32-bit integer.

*/

#include <climits>
#include <string>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    Brute Force. Very unpleasant problem, my advice is NOT to to it. It won't
    teach you anything. It's a pain.

*/

/* Time  Beats: 100.00% */
/* Space Beats:  24.35% */

/* Time  Complexity: O(N^3) */
/* Space Complexity: O(N^2) */
class Solution {
public:
    string minimizeResult(string expression)
    {
        const int N = expression.size();
        const int PLUS = expression.find('+');

        string str_left  = expression.substr(0, PLUS);
        string str_right = expression.substr(PLUS + 1);

        int min_val = INT_MAX;
        string result;

        for (unsigned i = 0; i < str_left.size(); i++)
        {
            for (unsigned j = 1; j <= str_right.size(); j++)
            {
                int left_multiplier  = (i == 0               ) ? 1 : stoi( str_left.substr(0, i));
                int right_multiplier = (j == str_right.size()) ? 1 : stoi(str_right.substr(j)   );

                int left_number  = stoi( str_left.substr(i)  );
                int right_number = stoi(str_right.substr(0,j));

                int current = left_multiplier * (left_number + right_number) * right_multiplier;

                if (current < min_val)
                {
                    min_val = current;
                    result = str_left.substr(0, i)  +
                             "("                    +
                             str_left.substr(i)     +
                             "+"                    +
                             str_right.substr(0, j) +
                             ")"                    +
                             str_right.substr(j);
                }
            }
        }

        return result;
    }
};
