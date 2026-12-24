/*
    ==============
    === MEDIUM ===
    ==============

    ==============================================
    2856) Minimum Array Length After Pair Removals
    ==============================================

    ============
    Description:
    ============

    Given an integer array num sorted in non-decreasing order.

    You can perform the following operation any number of times:

        + Choose two indices, i and j, where nums[i] < nums[j].

        + Then, remove the elements at indices i and j from nums. The remaining
          elements retain their original order, and the array is re-indexed.

    Return the minimum length of nums after applying the operation zero or more
    times.

    ========================================================
    FUNCTION: int minLengthAfterRemovals(vector<int>& nums);
    ========================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [1,2,3,4]
    Output: 0

    --- Example 2 ---
    Input: nums = [1,1,2,2,3,3]
    Output: 0

    --- Example 3 ---
    Input: nums = [1000000000,1000000000]
    Output: 2


    *** Constraints ***
    1 <= nums.length <= 10^5
    1 <= nums[i] <= 10^9
    nums is sorted in non-decreasing order.

*/

#include <queue>
#include <unordered_map>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 11.24% */
/* Space Beats:  7.69% */

/* Time  Complexity: O(N * logN) */
/* Space Complexity: O(N)        */
class Solution {
public:
    int minLengthAfterRemovals(vector<int>& nums)
    {
        unordered_map<int,int> freq;
        for (const int& num : nums)
            ++freq[num];

        priority_queue<int> max_heap;
        for (const auto& [num, frequency] : freq)
            max_heap.push(frequency);

        while (max_heap.size() >= 2)
        {
            auto one = max_heap.top(); max_heap.pop();
            auto two = max_heap.top(); max_heap.pop();

            --one;
            --two;

            if (one >= 1) max_heap.push(one);
            if (two >= 1) max_heap.push(two);
        }

        if (max_heap.empty())
            return 0;

        return max_heap.top();
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 31.95% */
/* Space Beats: 17.75% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution_Linear {
public:
    int minLengthAfterRemovals(vector<int>& nums)
    {
        const int N = nums.size();

        unordered_map<int, int> freq;
        for (const int& num : nums)
            ++freq[num];

        int max_frequency = 0;
        for (const auto& [val, frequency] : freq)
            max_frequency = max(max_frequency, frequency);

        if (max_frequency <= N/2)
            return N & 1;

        return 2*max_frequency - N;
    }
};
