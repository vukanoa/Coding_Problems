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
#include <vector>
using namespace std;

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
class Solution {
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
