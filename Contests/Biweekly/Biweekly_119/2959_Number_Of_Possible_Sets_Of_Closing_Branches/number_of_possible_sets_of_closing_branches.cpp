/*
    ============
    === HARD ===
    ============

    =================================================
    2595) Number of Possible Sets of Closing Branches
    =================================================

    ============
    Description:
    ============

    There is a company with n branches across the country, some of which are
    connected by roads. Initially, all branches are reachable from each other
    by traveling some roads.

    The company has realized that they are spending an excessive amount of time
    traveling between their branches. As a result, they have decided to close
    down some of these branches (possibly none). However, they want to ensure
    that the remaining branches have a distance of at most maxDistance from
    each other.

    The distance between two branches is the minimum total traveled length
    needed to reach one branch from another.

    You are given integers n, maxDistance, and a 0-indexed 2D array roads,
    where roads[i] = [ui, vi, wi] represents the undirected road between
    branches ui and vi with length wi.

    Return the number of possible sets of closing branches, so that any branch
    has a distance of at most maxDistance from any other.

    Note that, after closing a branch, the company will no longer have access
    to any roads connected to it.

    Note that, multiple roads are allowed.

    ===============================================================================
    FUNCTION: int numberOfSets(int n, int maxDistance, vector<vector<int>>& roads);
    ===============================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: n = 3, maxDistance = 5, roads = [[0,1,2],[1,2,10],[0,2,10]]
    Output: 5
    Explanation: The possible sets of closing branches are:
    - The set [2], after closing, active branches are [0,1] and they are reachable to each other within distance 2.
    - The set [0,1], after closing, the active branch is [2].
    - The set [1,2], after closing, the active branch is [0].
    - The set [0,2], after closing, the active branch is [1].
    - The set [0,1,2], after closing, there are no active branches.
    It can be proven, that there are only 5 possible sets of closing branches.

    --- Example 2 ---
    Input: n = 3, maxDistance = 5, roads = [[0,1,20],[0,1,10],[1,2,2],[0,2,2]]
    Output: 7
    Explanation: The possible sets of closing branches are:
    - The set [], after closing, active branches are [0,1,2] and they are reachable to each other within distance 4.
    - The set [0], after closing, active branches are [1,2] and they are reachable to each other within distance 2.
    - The set [1], after closing, active branches are [0,2] and they are reachable to each other within distance 2.
    - The set [0,1], after closing, the active branch is [2].
    - The set [1,2], after closing, the active branch is [0].
    - The set [0,2], after closing, the active branch is [1].
    - The set [0,1,2], after closing, there are no active branches.
    It can be proven, that there are only 7 possible sets of closing branches.

    --- Example 3 ---
    Input: n = 1, maxDistance = 10, roads = []
    Output: 2
    Explanation: The possible sets of closing branches are:
    - The set [], after closing, the active branch is [0].
    - The set [0], after closing, there are no active branches.
    It can be proven, that there are only 2 possible sets of closing branches.


    *** Constraints ***
    1 <= n <= 10
    1 <= maxDistance <= 10^5
    0 <= roads.length <= 1000
    roads[i].length == 3
    0 <= ui, vi <= n - 1
    ui != vi
    1 <= wi <= 1000
    All branches are reachable from each other by traveling some roads.

*/

#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 80.00% */
/* Space Beats: 71.82% */

/* Time  Complexity: O(2^V * V^3) */
/* Space Complexity: O(V^2)       */
class Solution {
public:
    int numberOfSets(int n, int maxDistance, vector<vector<int>>& roads)
    {
        const int V = n;
        const int E = roads.size();


        vector<vector<int>> dist(n, vector<int>(n, 1e5));

        for (const auto& road : roads)
        {
            dist[road[0]][road[1]] = min(dist[road[0]][road[1]], road[2]);
            dist[road[1]][road[0]] = min(dist[road[1]][road[0]], road[2]);
        }

        int total_combinations = 1 << n;

        int result = 1;
        for (int mask = 1; mask < total_combinations; ++mask)
            result += getMaxDistance(mask, n, dist) <= maxDistance;

        return result;
    }

private:
    int getMaxDistance(int mask, int n, vector<vector<int>> dist /* copy */)
    {
        int result = 0;
        for (int k = 0; k < n; k++) // Floyd-Warshall
        {
            if (mask & (1 << k))
            {
                for (int i = 0; i < n; i++)
                {
                    if (i != k && mask & (1 << i))
                    {
                        for (int j = 0; j < n; j++)
                        {
                            if (j != i && mask & (1 << j))
                                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]); 
                        }
                    }
                }
            }
        }


        for (int i = 0; i < n; i++)
        {
            if (mask & (1 << i))
            {
                for (int j = i + 1; j < n; j++)
                {
                    if (mask & (1 << j))
                        result = max(result, dist[i][j]);
                }
            }
        }

        return result;
    }
};
