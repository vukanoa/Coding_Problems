/*
    ============
    === HARD ===
    ============

    ============================
    685) Redundant Connection II
    ============================

    ============
    Description:
    ============

    In this problem, a rooted tree is a directed graph such that, there is
    exactly one node (the root) for which all other nodes are descendants of
    this node, plus every node has exactly one parent, except for the root node
    which has no parents.

    The given input is a directed graph that started as a rooted tree with n
    nodes (with distinct values from 1 to n), with one additional directed edge
    added. The added edge has two different vertices chosen from 1 to n, and
    was not an edge that already existed.

    The resulting graph is given as a 2D-array of edges. Each element of edges
    is a pair [ui, vi] that represents a directed edge connecting nodes ui and
    vi, where ui is a parent of child vi.

    Return an edge that can be removed so that the resulting graph is a rooted
    tree of n nodes. If there are multiple answers, return the answer that
    occurs last in the given 2D-array.

    ==================================================================================
    FUNCTION: vector<int> findRedundantDirectedConnection(vector<vector<int>>& edges);
    ==================================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: edges = [[1,2],[1,3],[2,3]]
    Output: [2,3]

    --- Example 2 ---
    Input: edges = [[1,2],[2,3],[3,4],[4,1],[1,5]]
    Output: [4,1]


    *** Constraints ***
    n == edges.length
    3 <= n <= 1000
    edges[i].length == 2
    1 <= ui, vi <= n
    ui != vi

*/

#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 100.00% */
/* Space Beats:  39.09% */

/* Time  Complexity: O(N * alpha(N)) */
/* Space Complexity: O(N)            */
class DSU {
private:
    vector<int> parent;
    vector<int> size;

    int components;

public:
    DSU(int n)
    {
        components = n;

        parent.resize(n+1);
        size.resize(n+1);

        for (int i = 0; i <= n; i++)
        {
            parent[i] = i;
            size[i]   = 1;
        }
    }

    int get_root(int node)
    {
        while (node != parent[node])
        {
            /* Inverse Ackerman function, <= 5 for ALL practical inputs */
            parent[node] = parent[parent[node]]; // O(alpha(V))

            node = parent[node];
        }

        return node;
    }

    bool union_components(int node_1, int node_2)
    {
        int root_1 = get_root(node_1);
        int root_2 = get_root(node_2);

        if (root_1 == root_2)
            return false; // We have NOT merged, they're already the same component

        if (size[root_1] < size[root_2])
            swap(root_1, root_2);

        parent[root_2] = root_1;
        size[root_1]  += size[root_2];

        --components; // Since we have merged TWO components into ONE

        return true; // We have INDEED perform a merge (i.e. union)
    }

    bool are_connected(int node_1, int node_2)
    {
        int root_1 = get_root(node_1);
        int root_2 = get_root(node_2);

        return root_1 == root_2;
    }
};

class Solution {
public:
    vector<int> findRedundantDirectedConnection(vector<vector<int>>& edges)
    {
        const int E = edges.size();
        const int N = E;

        vector<int> parent(N+1, -1);

        int first  = -1;
        int second = -1;
        int last   = -1;

        DSU dsu(N);

        for (int i = 0; i < E; i++)
        {
            const int& u = edges[i][0];
            const int& v = edges[i][1];

            if (parent[v] != -1)
            {
                first  = parent[v];
                second = i;

                continue;
            }

            parent[v] = i;

            if ( ! dsu.union_components(u, v))
                last = i;
        }

        if (last == -1)
            return edges[second];

        if (second == -1)
            return edges[last];

        return edges[first];
    }
};
