/*
    ============
    === HARD ===
    ============

    ===========================================
    4137) Sort Array Using Prefix Traversals II
    ===========================================

    ============
    Description:
    ============

    You are given an integer array nums of length n, where nums is a
    permutation of the integers in the range [0, n - 1].

    You are also given two integer arrays pre and cost of the same length.

    In one operation, choose an index i, reverse the prefix of nums of length
    pre[i], and pay cost[i]. You may perform any number of operations.

    For example, reversing the first 3 elements of [3, 0, 2, 1] results in [2,
    0, 3, 1].

    Return the minimum total cost required to sort the array in ascending
    order. If it is impossible to sort the array, return -1.

    ================================================================================
    FUNCTION: int sortArray(vector<int>& nums, vector<int>& pre, vector<int>& cost);
    ================================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [3,2,0,1], pre = [2,3,4], cost = [2,3,7]
    Output: 9
    Explanation:
        Reverse pre[2] = 4 elements with cost[2] = 7 to get nums = [1, 0, 2, 3].
        Reverse pre[0] = 2 elements with cost[0] = 2 to get nums = [0, 1, 2, 3].
        The total cost is 7 + 2 = 9.

    --- Example 2 ---
    Input: nums = [2,1,0], pre = [2,1], cost = [5,8]
    Output: -1
    Explanation:
    It is impossible to sort the array using the given prefix lengths, so the
    answer is -1.

    --- Example 3 ---
    Input: nums = [0,1,3,2], pre = [2,3,4], cost = [1,1,9]
    Output: 12
    Explanation:
        Reverse pre[1] = 3 elements with cost[1] = 1 to get nums = [3, 1, 0, 2].
        Reverse pre[2] = 4 elements with cost[2] = 9 to get nums = [2, 0, 1, 3].
        Reverse pre[1] = 3 elements with cost[1] = 1 to get nums = [1, 0, 2, 3].
        Reverse pre[0] = 2 elements with cost[0] = 1 to get nums = [0, 1, 2, 3].
        The total cost is 1 + 9 + 1 + 1 = 12.


    *** Constraints ***
    1 <= n == nums.length <= 8
    0 <= nums[i] <= n - 1
    1 <= pre.length == cost.length <= n
    1 <= pre[i] <= n
    1 <= cost[i] <= 10^5
    nums is a permutation of integers from 0 to n - 1.
    pre consists of unique integers.

*/

#include <algorithm>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 73.81% */
/* Space Beats: 70.19% */

/* Time  Complexity: O(N! * M * (N + log(N!))) */
/* Space Complexity: O(N! * N)                 */
class Solution {
public:
    int sortArray(vector<int>& nums, vector<int>& pre, vector<int>& cost)
    {
        const int N = nums.size();
        const int M = pre.size();

        string source(N, 0);
        string target(N, 0);
        for (int i = 0; i < N; i++)
        {
            source[i] = nums[i];
            target[i] = i;
        }

        unordered_map<string, int> min_distance;
        min_distance.insert( {source, 0} );

        priority_queue<pair<int, string>, vector<pair<int, string>>, greater<>> min_heap;
        min_heap.push( {0, source} );

        while ( ! min_heap.empty())
        {
            auto [distance, node] = min_heap.top();
            min_heap.pop();

            if (node == target)
                return distance;

            if (distance > min_distance[node])
                continue;

            for (int i = 0; i < M; i++)
            {
                int prefix_size = pre[i];
                int curr_cost   = cost[i];

                string neighbor = node;
                reverse(neighbor.begin(), neighbor.begin() + prefix_size);

                int new_distance = distance + curr_cost;

                if (min_distance.count(neighbor) == 0 || new_distance < min_distance[neighbor])
                {
                    min_distance[neighbor] = new_distance; // Relaxation

                    min_heap.push( {new_distance, neighbor} );
                }
            }
        }

        return -1;
    }
};
