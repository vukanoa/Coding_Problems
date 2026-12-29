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
#include <unordered_map>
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




/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 92.01% */
/* Space Beats: 47.08% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution_Linear {
public:
    vector<int> findOriginalArray(vector<int>& changed)
    {
        const int N = changed.size();
        vector<int> result;

        if (N & 1)
            return {};

        unordered_map<int,int> freq;
        for (int i = 0; i < N; i++)
            ++freq[changed[i]];

        for (const auto& [num, count] : freq)
        {
            if (num == 0)
            {
                if (count & 1)
                    return {};

                result.insert(result.end(), count / 2, 0);
            }
            else if (freq[num] > 0)
            {
                int current = num;

                // Walk down the chain
                while (current % 2 == 0 && freq.count(current / 2))
                    current /= 2;

                // Walk up and process all numbers within the chain
                while (freq.count(current))
                {
                    if (freq[current] > 0)
                    {
                        result.insert(result.end(), freq[current], current);

                        if (freq[2 * current] < freq[current])
                            return {};

                        freq[2 * current] -= freq[current];
                        freq[current] = 0;
                    }

                    current *= 2;
                }
            }
        }

        if (result.size() != N / 2)
            return {};

        return result;
    }
};
