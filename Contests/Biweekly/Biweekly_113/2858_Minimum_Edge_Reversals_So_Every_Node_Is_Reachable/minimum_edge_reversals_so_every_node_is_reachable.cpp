/*
    ============
    === HARD ===
    ============

    =======================================================
    2858) Minimum Edge Reversals So Every Node Is Reachable
    =======================================================

    ============
    Description:
    ============

    There is a simple directed graph with n nodes labeled from 0 to n - 1. The
    graph would form a tree if its edges were bi-directional.

    You are given an integer n and a 2D integer array edges, where edges[i] =
    [ui, vi] represents a directed edge going from node ui to node vi.

    An edge reversal changes the direction of an edge, i.e., a directed edge
    going from node ui to node vi becomes a directed edge going from node vi to
    node ui.

    For every node i in the range [0, n - 1], your task is to independently
    calculate the minimum number of edge reversals required so it is possible
    to reach any other node starting from node i through a sequence of directed
    edges.

    Return an integer array answer, where answer[i] is the minimum number of
    edge reversals required so it is possible to reach any other node starting
    from node i through a sequence of directed edges.

    ==========================================================================
    FUNCTION: vector<int> minEdgeReversals(int n, vector<vector<int>>& edges);
    ==========================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: n = 4, edges = [[2,0],[2,1],[1,3]]
    Output: [1,1,0,2]
    Explanation: The image above shows the graph formed by the edges.
    For node 0: after reversing the edge [2,0], it is possible to reach any other node starting from node 0.
    So, answer[0] = 1.
    For node 1: after reversing the edge [2,1], it is possible to reach any other node starting from node 1.
    So, answer[1] = 1.
    For node 2: it is already possible to reach any other node starting from node 2.
    So, answer[2] = 0.
    For node 3: after reversing the edges [1,3] and [2,1], it is possible to reach any other node starting from node 3.
    So, answer[3] = 2.

    --- Example 2 ---
    Input: n = 3, edges = [[1,2],[2,0]]
    Output: [2,0,1]
    Explanation: The image above shows the graph formed by the edges.
    For node 0: after reversing the edges [2,0] and [1,2], it is possible to reach any other node starting from node 0.
    So, answer[0] = 2.
    For node 1: it is already possible to reach any other node starting from node 1.
    So, answer[1] = 0.
    For node 2: after reversing the edge [1, 2], it is possible to reach any other node starting from node 2.
    So, answer[2] = 1.


    *** Constraints ***
    2 <= n <= 10^5
    edges.length == n - 1
    edges[i].length == 2
    0 <= ui == edges[i][0] < n
    0 <= vi == edges[i][1] < n
    ui != vi
    The input is generated such that if the edges were bi-directional, the graph would be a tree.

*/

#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 70.18% */
/* Space Beats: 61.48% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
private:
    vector<vector<pair<int, int>>> adj_list;
    vector<int> result;

public:
    vector<int> minEdgeReversals(int n, vector<vector<int>>& edges)
    {
        adj_list.resize(n);

        // Build bidirectional graph with edge costs
        for (const auto& edge : edges)
        {
            const int& u = edge[0];
            const int& v = edge[1];

            adj_list[u].push_back( {v, 0} ); // Original direction.
            adj_list[v].push_back( {u, 1} ); // Reverse  direction.
        }

        result.resize(n, 0);

        // Step 1: Calculate result for node 0 using DFS
        vector<bool> visited(n, false);
        result[0] = dfs(0, visited);

        // Step 2: Re-root to calculate results for all other nodes
        std::fill(visited.begin(), visited.end(), false);
        reroot(0, visited);

        return result;
    }

private:
    // A tree with N nodes has exactly N-1 edges and there's exactly ONE path
    // between any two nodes 
    int dfs(int node, vector<bool>& visited)
    {
        visited[node] = true;
        int reversals = 0;

        for (const auto& [neighbor, cost] : adj_list[node])
        {
            if ( ! visited[neighbor])
                reversals += cost + dfs(neighbor, visited);
        }

        return reversals;
    }

    void reroot(int node, vector<bool>& visited)
    {
        visited[node] = true;

        for (const auto& [neighbor, cost] : adj_list[node])
        {
            if ( ! visited[neighbor])
            {
                // When we move the root from "node" to "neighbor":
                // If original edge was node --> neighbor (cost=0), then we
                // need: neighbor --> node (cost=1), i.e.:
                //
                //   result[neighbor] = result[node] + 1
                //
                //
                // If original edge was neighbor --> node (cost=1), then we
                // need: node --> neighbor (cost=0), i.e.:
                // 
                //   result[neighbor] = result[node] - 1
                //
                // So the change in cost is: 1 - 2*cost
                result[neighbor] = result[node] + 1 - 2 * cost;

                reroot(neighbor, visited);
            }
        }
    }
};
