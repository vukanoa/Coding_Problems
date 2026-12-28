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

#include <numeric>
#include <utility>
#include <map>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    All 3 Solutions in this file are effectively the same, though some people
    might prefer one implemention over the remaining two.

*/

/* Time  Beats: 71.78% */
/* Space Beats: 28.30% */

/* Time  Complexity: O(N * log(MAX(nums))) */
/* Space Complexity: O(log(MAX(nums)))     */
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

            for (const Group& prev_group : prev_groups)
            {
                int new_AND_val = prev_group.AND_val & nums[i];
                int new_GCD_val = my_gcd(prev_group.GCD_val, nums[i]);

                const int SIZE = curr_groups.size();

                if (curr_groups[SIZE-1].AND_val == new_AND_val &&
                    curr_groups[SIZE-1].GCD_val == new_GCD_val)
                {
                    curr_groups[SIZE-1].count += prev_group.count;
                }
                else
                {
                    curr_groups.push_back( {new_AND_val, new_GCD_val, prev_group.count} );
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




/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 50.00% */
/* Space Beats: 30.00% */

/* Time  Complexity: O(N * log(MAX(nums))) */
/* Space Complexity: O(N)                  */
class Solution_2 {
public:
    long long countSubarrays(vector<int>& nums)
    {
        map<pair<int, int>, long long> prev;

        long long result = 0;

        for (const int& num : nums)
        {
            map<pair<int, int>, long long> curr;

            ++curr[ {num, num} ];

            for (const auto& [values, count] : prev)
            {
                int and_val = values.first & num;
                int gcd_val = std::gcd(values.second, num);

                curr[ {and_val, gcd_val} ] += count;
            }

            for (const auto& [values, count] : curr)
            {
                if (values.first == values.second)
                    result += count;
            }

            prev = std::move(curr);
        }

        return result;
    }
};



/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 99.89% */
/* Space Beats: 83.40% */

/* Time  Complexity: O(N * log(MAX(nums))) */
/* Space Complexity: O(N)                  */
class Solution_3 {
public:
    long long countSubarrays(vector<int>& nums)
    {
        const int N = nums.size();
        long long reuslt = 0LL;

        vector<int> AND_values(N);
        vector<int> GCD_values(N);

        int valid = 0;

        for (int right_idx = 0; right_idx < N; right_idx++)
        {
            AND_values[right_idx] = nums[right_idx];
            GCD_values[right_idx] = nums[right_idx];

            ++valid;

            for (int left_idx = right_idx-1; left_idx >= 0; left_idx--)
            {
                int new_AND_val = AND_of(AND_values[left_idx], nums[right_idx]);
                int new_GCD_val = GCD_of(GCD_values[left_idx], nums[right_idx]);

                if (new_AND_val == AND_values[left_idx] &&
                    new_GCD_val == GCD_values[left_idx])
                {
                    break;
                }

                if (AND_values[left_idx] == GCD_values[left_idx])
                    --valid;

                AND_values[left_idx] = new_AND_val;
                GCD_values[left_idx] = new_GCD_val;

                if (AND_values[left_idx] == GCD_values[left_idx])
                    ++valid;
            }

            reuslt += valid;
        }

        return reuslt;
    }

private:
    static inline long long AND_of(long long a, long long b)
    {
        return a & b;
    }

    static inline long long GCD_of(long long a, long long b)
    {
        return std::gcd(a, b);
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 90.00% */
/* Space Beats: 90.00% */

/* Time Complexity:  O(N * log(N) * log(MAX(nums))) */
/* Space Complexity: O(N)                           */
class Solution_Segmen_Tree {
private:
    class Segment_Tree {
        private:
            vector<pair<long long, long long>> seg_tree;
        public:
            Segment_Tree(int n)
                : seg_tree(4 * n)
            {
            }

            void construct(int idx, int start, int end, vector<int>& nums)
            {
                if (start == end)
                {
                    seg_tree[idx] = {nums[start], nums[start]};
                    return;
                }

                int mid = start + (end - start) / 2;

                construct(2*idx + 1, start, mid, nums);
                construct(2*idx + 2, mid+1, end, nums);

                seg_tree[idx] = merge(seg_tree[2*idx + 1],
                                      seg_tree[2*idx + 2]);
            }

            int first_change(int idx, int start, int end, int pos,
                             pair<long long, long long>& curr)
            {
                if (end < pos) // No Overlap
                    return -1;

                if (pos <= start) // Total Overlap
                {
                    if (merge(curr, seg_tree[idx]) == curr)
                        return -1;
                }

                if (start == end)
                    return start;

                // Partial Overlap
                int mid = start + (end - start) / 2;

                int left = first_change(2*idx + 1, start, mid, pos, curr);

                if (left != -1)
                    return left;

                return first_change(2*idx + 2, mid+1, end, pos, curr);
            }

        private:
            long long AND_of(long long a, long long b)
            {
                return a & b;
            }

            long long GCD_of(long long a, long long b)
            {
                return std::gcd(a, b);
            }

            pair<long long, long long> merge(pair<long long, long long> left,
                    pair<long long, long long> right)
            {
                return {
                    AND_of(left.first,  right.first),
                    GCD_of(left.second, right.second)
                };
            }

    };

public:
    long long countSubarrays(vector<int>& nums)
    {
        const int N = nums.size();

        Segment_Tree seg_tree(N);
        seg_tree.construct(0, 0, N-1, nums);

        long long result = 0;

        // Fix the left point and search in segments for right
        for (int left = 0; left < N; left++)
        {
            int right = left;
            pair<long long, long long> curr = {nums[left], nums[left]};

            while (right < N)
            {
                // Find the first index where AND or GCD changes
                int change = seg_tree.first_change(0, 0, N-1, right+1, curr);

                if (curr.first == curr.second)
                    result += (change == -1 ? N - right : change - right);

                if (change == -1)
                    break;

                curr = {AND_of(curr.first,  1LL * nums[change]),
                        GCD_of(curr.second, 1LL * nums[change])};

                right = change;
            }
        }

        return result;
    }

private:
    long long AND_of(long long a, long long b)
    {
        return a & b;
    }

    long long GCD_of(long long a, long long b)
    {
        return std::gcd(a, b);
    }
};
