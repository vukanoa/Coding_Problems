/*
    ==============
    === MEDIUM ===
    ==============

    ====================================
    2086) Minimum Number of Food Buckets
    ====================================

    ============
    Description:
    ============


    You are given a 0-indexed string hamsters where hamsters[i] is either:

        + 'H' indicating that there is a hamster at index i, or
        + '.' indicating that index i is empty.

    You will add some number of food buckets at the empty indices in order to
    feed the hamsters. A hamster can be fed if there is at least one food
    bucket to its left or to its right. More formally, a hamster at index i can
    be fed if you place a food bucket at index i - 1 and/or at index i + 1.

    Return the minimum number of food buckets you should place at empty indices
    to feed all the hamsters or -1 if it is impossible to feed all of them.


    ==============================================
    FUNCTION: int minimumBuckets(string hamsters);
    ==============================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: hamsters = "H..H"
    Output: 2
    Explanation: We place two food buckets at indices 1 and 2.
    It can be shown that if we place only one food bucket, one of the hamsters
    will not be fed.


    --- Example 2 ---
    Input: hamsters = ".H.H."
    Output: 1
    Explanation: We place one food bucket at index 2.


    --- Example 3 ---
    Input: hamsters = ".HHH."
    Output: -1
    Explanation: If we place a food bucket at every empty index as shown, the
                 hamster at index 2 will not be able to eat.


    *** Constraints ***
    1 <= hamsters.length <= 10^5
    hamsters[i] is either'H' or '.'.

*/

#include <string>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 58.27% */
/* Space Beats: 37.00% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(1) */
class Solution {
public:
    int minimumBuckets(string hamsters)
    {
        const int N = hamsters.size();

        if (N == 1)
            return hamsters[0] == 'H' ? -1 : 0;

        if (hamsters[0] == 'H' && hamsters[1] == 'H') // Begins with "HH"
            return -1;

        if (hamsters[N-2] == 'H' && hamsters[N-1] == 'H') // Ends with "HH"
            return -1;

        if (hamsters.find("HHH") != string::npos) // There is "HHH" inside
            return -1; // because middle hamster CANNOT be fed


        int result = 0;

        int i = 0;
        while (i < N-1)
        {
            if (hamsters[i] == '.')
            {
                i += 1;
                continue;
            }

            if (i < N-2 && hamsters[i+1] == '.' && hamsters[i+2] == 'H')
                i += 3;
            else
                i += 1;

            ++result;
        }

        // i == N-1 is needed because what if it ends in "...H.H"?
        // Then we'd have our 'i' point at N and not N-1 and therefore we
        // should NOT add a food bucket for the very last hamster as that is
        // already taken care of
        if (i == N-1 && hamsters.back() == 'H')
            ++result;

        return result;
    }
};
