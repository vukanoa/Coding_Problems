/*
    ==============
    === MEDIUM ===
    ==============

    =======================================
    2368) Reachable Nodes with Restrictions
    =======================================

    ============
    Description:
    ============

    There is an undirected tree with n nodes labeled from 0 to n - 1 and n - 1
    edges.

    You are given a 2D integer array edges of length n - 1 where edges[i] =
    [ai, bi] indicates that there is an edge between nodes ai and bi in the
    tree. You are also given an integer array restricted which represents
    restricted nodes.

    Return the maximum number of nodes you can reach from node 0 without
    visiting a restricted node.

    =====
    Note: that node 0 will not be a restricted node. 
    =====

    =========================================================================================
    FUNCTION: int reachableNodes(int n, vector<vector<int>>& edges, vector<int>& restricted);
    =========================================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: n = 7, edges = [[0,1],[1,2],[3,1],[4,0],[0,5],[5,6]], restricted = [4,5]
    Output: 4
    Explanation: The diagram above shows the tree.
    We have that [0,1,2,3] are the only nodes that can be reached from node 0
    without visiting a restricted node.


    --- Example 2 ---
    Input: n = 7, edges = [[0,1],[0,2],[0,5],[0,4],[3,2],[6,5]], restricted = [4,2,1]
    Output: 3
    Explanation: The diagram above shows the tree.
    We have that [0,5,6] are the only nodes that can be reached from node 0
    without visiting a restricted node.


    *** Constraints ***
    2 <= n <= 10^5
    edges.length == n - 1
    edges[i].length == 2
    0 <= ai, bi < n
    ai != bi
    edges represents a valid tree.
    1 <= restricted.length < n
    1 <= restricted[i] < n
    All the values of restricted are unique.

*/

#include <queue>
#include <unordered_set>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 48.81% */
/* Space Beats: 49.65% */

/* Time  Complexity: O(V + E) */
/* Space Complexity: O(V + E) */
class Solution_BFS {
public:
    int reachableNodes(int n, vector<vector<int>>& edges, vector<int>& restricted)
    {
        const int V = n;
        const int E = edges.size();

        int result = 0;
        unordered_set<int> uset_restricted(restricted.begin(), restricted.end());

        /* Build an Adjacency List */
        vector<vector<int>> adj_list(n, vector<int>());
        for (const auto& edge : edges)
        {
            const int& a = edge[0];
            const int& b = edge[1];
            
            // UNDIRECTED edge
            adj_list[a].push_back(b);
            adj_list[b].push_back(a);
        }

        /* BFS */
        queue<int> queue;
        queue.push(0); // Since root=0 is NEVER restricted

        vector<int> visited(n, false);
        visited[0] = true;

        while ( ! queue.empty())
        {
            int size = queue.size();

            while (size > 0)
            {
                int node = queue.front();
                queue.pop();

                ++result;

                for (const auto& neighbor : adj_list[node])
                {
                    if (visited[neighbor])
                        continue;

                    const int& child = neighbor; // For readability
                    if (uset_restricted.count(child))
                        continue;

                    visited[child] = true;
                    queue.push(child);
                }
                
                // Decrement
                --size;
            }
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

/* Time  Beats: 53.43% */
/* Space Beats: 36.78% */

/* Time  Complexity: O(V + E) */
/* Space Complexity: O(V + E) */
class Solution_DFS {
private:
public:
    int reachableNodes(int n, vector<vector<int>>& edges, vector<int>& restricted)
    {
        const int V = n;
        const int E = edges.size();

        int result = 0;
        unordered_set<int> uset_restricted(restricted.begin(), restricted.end());

        /* Build an Adjacency List */
        vector<vector<int>> adj_list(n, vector<int>());
        for (const auto& edge : edges)
        {
            const int& a = edge[0];
            const int& b = edge[1];

            // UNDIRECTED edge
            adj_list[a].push_back(b);
            adj_list[b].push_back(a);
        }

        vector<int> visited(n, false);
        visited[0] = true;

        /* DFS */
        dfs(0, adj_list, visited, uset_restricted, result);

        return result;
    }

    void dfs(int node,
            vector<vector<int>>& adj_list,
            vector<int>& visited,
             unordered_set<int>& uset_restricted,
             int& result)
    {
        ++result;

        for (const auto& neighbor : adj_list[node])
        {
            if (visited[neighbor])
                continue;

            const int& child = neighbor; // For readability
            if (uset_restricted.count(child))
                continue;

            visited[child] = true;
            dfs(child, adj_list, visited, uset_restricted, result);
        }
    }
};
