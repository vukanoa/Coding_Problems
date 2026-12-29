/*
    ==============
    === MEDIUM ===
    ==============

    ============================================
    2007) Find Original Array from Doubled Array
    ============================================

    ============
    Description:
    ============

    An integer array original is transformed into a doubled array changed by
    appending twice the value of every element in original, and then randomly
    shuffling the resulting array.

    Given an array changed, return original if changed is a doubled array. If
    changed is not a doubled array, return an empty array. The elements in
    original may be returned in any order.

    ==============================================================
    FUNCTION: vector<int> findOriginalArray(vector<int>& changed);
    ==============================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: changed = [1,3,4,2,6,8]
    Output: [1,3,4]
    Explanation: One possible original array could be [1,3,4]:
    - Twice the value of 1 is 1 * 2 = 2.
    - Twice the value of 3 is 3 * 2 = 6.
    - Twice the value of 4 is 4 * 2 = 8.
    Other original arrays could be [4,3,1] or [3,1,4].

    --- Example 2 ---
    Input: changed = [6,3,0,1]
    Output: []
    Explanation: changed is not a doubled array.

    --- Example 3 ---
    Input: changed = [1]
    Output: []
    Explanation: changed is not a doubled array.


    *** Constraints ***
    1 <= changed.length <= 10^5
    0 <= changed[i] <= 10^5

*/

#include <map>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 12.96% */
/* Space Beats: 16.63% */

/* Time  Complexity: O(N * logN) */
/* Space Complexity: O(N)        */
class Solution {
public:
    vector<int> findOriginalArray(vector<int>& changed)
    {
        const int N = changed.size();
        vector<int> result;
        
        if (N & 1)
            return {};

        map<int,int> freq;
        for (int i = 0; i < N; i++)
            ++freq[changed[i]];

        if (freq[0] & 1)
            return {};
        
        vector<int> vec(freq[0] / 2, 0);
        result.insert(result.end(), vec.begin(), vec.end());

        for (const auto& [num, count] : freq)
        {
            if (num == 0 || count == 0)
                continue;
            
            if (freq[num] > freq[2 * num])
                return {};

            vector<int> tmp( min(freq[num], freq[2 * num]), num);
            result.insert(result.end(), tmp.begin(), tmp.end());

            freq[2 * num] -= freq[num];
        }
        

        if (result.size() != N/2)
            return {};
        
        return result;
    }
};
