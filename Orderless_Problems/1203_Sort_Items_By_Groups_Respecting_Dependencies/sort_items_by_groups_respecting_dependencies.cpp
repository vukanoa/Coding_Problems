/*
    ============
    === HARD ===
    ============

    ==================================================
    1203) Sort Items by Groups Respecting Dependencies
    ==================================================

    ============
    Description:
    ============

    There are n items each belonging to zero or one of m groups where group[i]
    is the group that the i-th item belongs to and it's equal to -1 if the i-th
    item belongs to no group. The items and the groups are zero indexed. A
    group can have no item belonging to it.

    Return a sorted list of the items such that:

        + The items that belong to the same group are next to each other in the
          sorted list.

        + There are some relations between these items where beforeItems[i] is
          a list containing all the items that should come before the i-th item
          in the sorted array (to the left of the i-th item).

    Return any solution if there is more than one solution and return an empty
    list if there is no solution.

    ====================================================================================================
    FUNCTION: vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems);
    ====================================================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3,6],[],[],[]]
    Output: [6,3,4,1,5,2,0,7]

    --- Example 2 ---
    Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3],[],[4],[]]
    Output: []
    Explanation: This is the same as example 1 except that 4 needs to be before 6 in the sorted list.


    *** Constraints ***
    1 <= m <= n <= 3 * 10^4
    group.length == beforeItems.length == n
    -1 <= group[i] <= m - 1
    0 <= beforeItems[i].length <= n - 1
    0 <= beforeItems[i][j] <= n - 1
    i != beforeItems[i][j]
    beforeItems[i] does not contain duplicates elements.

*/

#include <queue>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 52.55% */
/* Space Beats: 58.18% */

/* Time  Complexity: O(n + m + E) */
/* Space Complexity: O(n + m + E) */
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems)
    {
        /* Assign Unique Groups */
        for (int node = 0; node < n; node++)
        {
            if (group[node] == -1)
                group[node] = m++;
        }

        /* Group to Nodes */
        vector<vector<int>> group_to_nodes(m, vector<int>());

        for (int node = 0; node < n; node++)
            group_to_nodes[group[node]].push_back(node);


        /* Build Adjacency Lists */
        vector<vector<int>> adj_list(n, vector<int>());
        vector<vector<int>> group_adj_list(m, vector<int>());

        vector<int> indegree(n, 0);
        vector<int> indegree_of_group(m, 0);

        for (int node = 0; node < n; node++)
        {
            for (const int& dependent_on : beforeItems[node])
            {
                adj_list[dependent_on].push_back(node);
                ++indegree[node];

                if (group[dependent_on] != group[node])
                {
                    group_adj_list[group[dependent_on]].push_back(group[node]);
                    ++indegree_of_group[group[node]];
                }
            }
        }

        /* Items Topological Sort */
        vector<int> topo_sort;
        topo_sort.reserve(n);

        queue<int> queue;

        for (int node = 0; node < n; node++)
        {
            if (indegree[node] == 0)
                queue.push(node);
        }

        while (!queue.empty())
        {
            int node = queue.front();
            queue.pop();

            topo_sort.push_back(node);

            for (const int& neighbor : adj_list[node])
            {
                --indegree[neighbor];

                if (indegree[neighbor] == 0)
                    queue.push(neighbor);
            }
        }

        if (topo_sort.size() != n)
            return {};

        /* Groups Topological Sort */
        vector<int> groups_topo_sort;
        groups_topo_sort.reserve(m);

        for (int curr_group = 0; curr_group < m; curr_group++)
        {
            if (indegree_of_group[curr_group] == 0)
                queue.push(curr_group);
        }

        while (!queue.empty())
        {
            int curr_group = queue.front();
            queue.pop();

            groups_topo_sort.push_back(curr_group);

            for (const int& neighbor : group_adj_list[curr_group])
            {
                --indegree_of_group[neighbor];

                if (indegree_of_group[neighbor] == 0)
                    queue.push(neighbor);
            }
        }

        if (groups_topo_sort.size() != m)
            return {};

        /* Build Result */
        vector<vector<int>> sorted_groups(m);

        for (const int& node : topo_sort)
            sorted_groups[group[node]].push_back(node);

        vector<int> result;
        result.reserve(n);

        for (const int& curr_group : groups_topo_sort)
        {
            for (const int& node : sorted_groups[curr_group])
                result.push_back(node);
        }

        return result;
    }
};
