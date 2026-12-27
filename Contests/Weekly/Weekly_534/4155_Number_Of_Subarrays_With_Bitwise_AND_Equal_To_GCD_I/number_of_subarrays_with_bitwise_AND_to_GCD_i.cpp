/*
    ==============
    === MEDIUM ===
    ==============

    =========================================================
    4155) Number of Subarrays With Bitwise AND Equal to GCD I
    =========================================================

    ============
    Description:
    ============

    You are given an integer array nums.

    Return the number of subarrays a of nums in which the bitwise AND of all
    elements in a equals gcd(a).

    Two subarrays are different if they start or end at different indices.

    ======================================================
    FUNCTION: long long countSubarrays(vector<int>& nums);
    ======================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [2,6,3]
    Output: 4

    --- Example 2 ---
    Input: nums = [1,3,7]
    Output: 5

    --- Example 3 ---
    Input: nums = [4,4,4]
    Output: 6

    *** Constraints ***
    1 <= nums.length <= 10^5
    1 <= nums[i] <= 10^9

*/

#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 71.78% */
/* Space Beats: 28.30% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
private:
    class Group {
    public:   
        int AND_val;
        int GCD_val;

        long long count;
    };
    
public:
    long long countSubarrays(vector<int>& nums)
    {
        const int N = nums.size();
        long long result = 0LL;

        vector<Group> prev_groups; // Groups for subarrays ending at i-1

        for (int i = 0; i < N; i++)
        {
            vector<Group> curr_groups;
            curr_groups.push_back( {nums[i], nums[i], 1} ); // Subarray [i, i]

            for (const Group& group : prev_groups)
            {
                int new_AND_val = group.AND_val & nums[i];
                int new_GCD_val = my_gcd(group.GCD_val, nums[i]);

                const int SIZE = curr_groups.size();

                if (curr_groups[SIZE-1].AND_val == new_AND_val &&
                    curr_groups[SIZE-1].GCD_val == new_GCD_val)
                {
                    curr_groups[SIZE-1].count += group.count;
                }
                else
                {
                    curr_groups.push_back( {new_AND_val, new_GCD_val, group.count} );
                }
            }

            for (const Group& group : curr_groups)
            {
                if (group.AND_val == group.GCD_val)
                    result += group.count;
            }

            prev_groups = std::move(curr_groups);
        }

        return result;
    }

private:
    int my_gcd(int a, int b)
    {
        while (b > 0)
        {
            int tmp = b;

            b = a % b;
            a = tmp;
        }

        return a;
    }
};
