/*
    ============
    === EASY ===
    ============

    ===============================
    1791) Find Center of Star Graph
    ===============================

    ============
    Description:
    ============

    There is an undirected star graph consisting of n nodes labeled from 1 to
    n. A star graph is a graph where there is one center node and exactly n - 1
    edges that connect the center node with every other node.

    You are given a 2D integer array edges where each edges[i] = [ui, vi]
    indicates that there is an edge between the nodes ui and vi. Return the
    center of the given star graph.

    =====================================================
    FUNCTION: int findCenter(vector<vector<int>>& edges);
    =====================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: edges = [[1,2],[2,3],[4,2]]
    Output: 2
    Explanation: As shown in the figure above, node 2 is connected to every
                 other node, so 2 is the center.

    --- Example 2 ---
    Input: edges = [[1,2],[5,1],[1,3],[1,4]]
    Output: 1


    *** Constraints ***
    3 <= n <= 10^5
    edges.length == n - 1
    edges[i].length == 2
    1 <= ui, vi <= n
    ui != vi
    The given edges represent a valid star graph.

*/

#include <bitset>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    All nodes but one have a degree of exactly 1.
    Why?

    Because each non-star node is connected ONLY to the star-node.

    Therefore, as soon as we find a node that has a degree of 2, we return it
    since that is CERTAINLY a star-node.

*/
/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 100.00% */
/* Space Beats:  27.42% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
public:
    int findCenter(vector<vector<int>>& edges)
    {
        static constexpr int MAX_N = 1e5;

        bitset<MAX_N + 1> visited = 0;

        for (const auto& edge: edges)
        {
            const int& u = edge[0];
            const int& v = edge[1];

            if (visited[u]) return u;
            if (visited[v]) return v;

            visited[u] = 1;
            visited[v] = 1;
        }

        return -1;
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    Star-node CERTAINLY appears in ALL edges. Therefore, just find out which
    node appears twice in the first two edges.

*/

/* Time  Beats: 96.51% */
/* Space Beats: 77.19% */

/* Time  Complexity: O(1) */
/* Space Complexity: O(1) */
class Solution_Constant {
public:
    int findCenter(vector<vector<int>>& edges)
    {
        const int& one_src = edges[0][0];
        const int& one_dst = edges[0][1];

        const int& two_src = edges[1][0];
        const int& two_dst = edges[1][1];

        if (one_src == two_src ||
            one_src == two_dst)
        {
            return one_src;
        }

        return one_dst;
    }
};
