/*
    ============
    === EASY ===
    ============

    ======================================
    2231) Largest Number After Digit Swaps
    ======================================

    ============
    Description:
    ============

    You are given a positive integer num. You may swap any two digits of num
    that have the same parity (i.e. both odd digits or both even digits).

    Return the largest possible value of num after any number of swaps.

    ======================================
    FUNCTION: int largestInteger(int num);
    ======================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: num = 1234
    Output: 3412
    Explanation: Swap the digit 3 with the digit 1, this results in the number
    3214.
    Swap the digit 2 with the digit 4, this results in the number 3412.
    Note that there may be other sequences of swaps but it can be shown that
    3412 is the largest possible number. Also note that we may not swap the
    digit 4 with the digit 1 since they are of different parities.


    --- Example 2 ---
    Input: num = 65875
    Output: 87655
    Explanation: Swap the digit 8 with the digit 6, this results in the number
    85675.
    Swap the first digit 5 with the digit 7, this results in the number 87655.
    Note that there may be other sequences of swaps but it can be shown that
    87655 is the largest possible number.



    *** Constraints ***
    1 <= num <= 10^9

*/

#include <queue>
#include <string>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 100.00% */
/* Space Beats:  56.41% */

/* Time  Complexity: O(N * logN) */
/* Space Complexity: O(N)        */
class Solution {
public:
    int largestInteger(int num)
    {
        string str_num = to_string(num);

        priority_queue<char> odd_max_heap;
        priority_queue<char> even_max_heap;

        for (const char& chr : str_num)
        {
            if ((chr - '0') & 1) // Odd digit
                odd_max_heap.push(chr);
            else
                even_max_heap.push(chr);
        }

        const int SIZE = str_num.size();
        string result;
        result.reserve(SIZE);
        
        for (int i = 0; i < SIZE; i++)
        {
            if ((str_num[i] - '0') & 1)
            {
                result += odd_max_heap.top();
                odd_max_heap.pop();
            }
            else
            {
                result += even_max_heap.top();
                even_max_heap.pop();
            }
        }

        return stoi(result);
    }
};
