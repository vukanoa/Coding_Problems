/*
    ==============
    === MEDIUM ===
    ==============

    ===========================================
    2857) Count Pairs of Points With Distance K
    ===========================================

    ============
    Description:
    ============

    You are given a 2D integer array coordinates and an integer k, where
    coordinates[i] = [xi, yi] are the coordinates of the ith point in a 2D
    plane.

    We define the distance between two points (x1, y1) and (x2, y2) as (x1 XOR
    x2) + (y1 XOR y2) where XOR is the bitwise XOR operation.

    Return the number of pairs (i, j) such that i < j and the distance between
    points i and j is equal to k.

    ==================================================================
    FUNCTION: int countPairs(vector<vector<int>>& coordinates, int k);
    ==================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: coordinates = [[1,2],[4,2],[1,3],[5,2]], k = 5
    Output: 2
    Explanation: We can choose the following pairs:
    - (0,1): Because we have (1 XOR 4) + (2 XOR 2) = 5.
    - (2,3): Because we have (1 XOR 5) + (3 XOR 2) = 5.

    --- Example 2 ---
    Input: coordinates = [[1,3],[1,3],[1,3],[1,3],[1,3]], k = 0
    Output: 10
    Explanation: Any two chosen pairs will have a distance of 0. There are 10
                 ways to choose two pairs.


    *** Constraints ***
    2 <= coordinates.length <= 50000
    0 <= xi, yi <= 10^6
    0 <= k <= 100

*/

#include <unordered_map>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    As, N is (5 * 10^4) and k is 100, that HIGHLY indicates that we should
    do something with 'k'.
    
    Therefore, for each pair, we consider each possible value of k and then
    we check whether such pair exists or not.
    
    For a pair {x, y}, we need to find {a, b} such that x ^ a + y ^ b == k
    and since we're going through ALL k values, then we do this:
    
        0. x ^ a == 0  &&  y ^ b == k    ,    or we can say:    x ^ 0 == a  &&  y ^ k       == b thus check whether {a, b} exists
        1. x ^ a == 1  &&  y ^ b == k - 1,    or we can say:    x ^ 1 == a  &&  y ^ (k - 1) == b thus check whether {a, b} exists
        2. x ^ a == 2  &&  y ^ b == k - 2,    or we can say:    x ^ 2 == a  &&  y ^ (k - 2) == b thus check whether {a, b} exists
        ...
        ...
        ...
        k. x ^ a == k  &&  y ^ b == 0    ,    or we can say:    x ^ k == a  &&  y ^ 0       == b thus check whether {a, b} exists

*/

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 47.94% */
/* Space Beats:  6.85% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
public:
    int countPairs(vector<vector<int>>& coordinates, int k)
    {
        long long result = 0LL;

        unordered_map<int, unordered_map<int, int>> freq;

        for (const auto& cord : coordinates)
        {
            const int& x = cord[0];
            const int& y = cord[1];

            for (int curr_k_val = 0; curr_k_val <= k; curr_k_val++)
            {
                int a = x ^ curr_k_val;
                int b = y ^ (k - curr_k_val);

                if (freq[a].count(b))
                    result += freq[a][b];
            }

            ++freq[x][y];
        }

        return result;
    }
};
