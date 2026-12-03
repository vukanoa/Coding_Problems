/*
    ==============
    === MEDIUM ===
    ==============

    =================================
    470) Implement RAnd10 Using Rand7
    =================================

    ============
    Description:
    ============

    Given the API rand7() that generates a uniform random integer in the range
    [1, 7], write a function rand10() that generates a uniform random integer
    in the range [1, 10]. You can only call the API rand7(), and you shouldn't
    call any other API. Please do not use a language's built-in random API.

    Each test case will have one internal argument n, the number of times that
    your implemented function rand10() will be called while testing. Note that
    this is not an argument passed to rand10().

    ---------------
    -- Follow Up --
    ---------------

    What is the expected value for the number of calls to rand7() function?

    Could you minimize the number of calls to rand7()?



    ===============================
    CLASS:
    class Solution {
    public:
        int rand10()
        {
            
        }
    };
    ===============================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: n = 1
    Output: [2]

    --- Example 2 ---
    Input: n = 2
    Output: [2,8]

    --- Example 3 ---
    Input: n = 3
    Output: [3,8,10]


    *** Constraints ***
    1 <= n <= 10^5

*/

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 45.87% */
/* Space Beats: 95.62% */

/* Time  Complexity: O() */
/* Space Complexity: O(`) */
class Solution {
public:
    int rand10() {
        // initialising the values

        int n = rand7();
        int m = 7;
        // making sure n is in the right 1-5 range and, if we can, we settle m too
        while (n > 5) {
            m = n - 5;
            n = rand7();
        }

        // if m was not settled, we do it here
        while (m == 7)
            m = rand7();

        return (m % 2 ? 5 : 0) + n;
    }
};
