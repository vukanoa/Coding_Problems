/*
    ============
    === HARD ===
    ============

    ========================================
    2076) Process Restricted Friend Requests
    ========================================

    ============
    Description:
    ============

    You are given an integer n indicating the number of people in a network.
    Each person is labeled from 0 to n - 1.

    You are also given a 0-indexed 2D integer array restrictions, where
    restrictions[i] = [xi, yi] means that person xi and person yi cannot become
    friends, either directly or indirectly through other people.

    Initially, no one is friends with each other. You are given a list of
    friend requests as a 0-indexed 2D integer array requests, where requests[j]
    = [uj, vj] is a friend request between person uj and person vj.

    A friend request is successful if uj and vj can be friends. Each friend
    request is processed in the given order (i.e., requests[j] occurs before
    requests[j + 1]), and upon a successful request, uj and vj become direct
    friends for all future friend requests.

    Return a boolean array result, where each result[j] is true if the jth
    friend request is successful or false if it is not.

    =====
    Note: If uj and vj are already direct friends, the request is still
          successful. 
    =====

    ===============================================================================================================
    FUNCTION: vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests);
    ===============================================================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: n = 3, restrictions = [[0,1]], requests = [[0,2],[2,1]]
    Output: [true,false]
    Explanation:
    Request 0: Person 0 and person 2 can be friends, so they become direct friends. 
    Request 1: Person 2 and person 1 cannot be friends since person 0 and person 1 would be indirect friends (1--2--0).

    --- Example 2 ---
    Input: n = 3, restrictions = [[0,1]], requests = [[1,2],[0,2]]
    Output: [true,false]
    Explanation:
    Request 0: Person 1 and person 2 can be friends, so they become direct friends.
    Request 1: Person 0 and person 2 cannot be friends since person 0 and person 1 would be indirect friends (0--2--1).

    --- Example 3 ---
    Input: n = 5, restrictions = [[0,1],[1,2],[2,3]], requests = [[0,4],[1,2],[3,1],[3,4]]
    Output: [true,false,true,false]
    Explanation:
    Request 0: Person 0 and person 4 can be friends, so they become direct friends.
    Request 1: Person 1 and person 2 cannot be friends since they are directly restricted.
    Request 2: Person 3 and person 1 can be friends, so they become direct friends.
    Request 3: Person 3 and person 4 cannot be friends since person 0 and person 1 would be indirect friends (0--4--3--1).


    *** Constraints ***
    2 <= n <= 1000
    0 <= restrictions.length <= 1000
    restrictions[i].length == 2
    0 <= xi, yi <= n - 1
    xi != yi
    1 <= requests.length <= 1000
    requests[j].length == 2
    0 <= uj, vj <= n - 1
    uj != vj

*/

#include <unordered_set>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 90.25% */
/* Space Beats: 99.06% */

/* Time  Complexity: O(n * R * alpha(n)) */ // R <==> restrictions.size()
/* Space Complexity: O(n  +  Q)          */ // Q <==> requests.size()
class DSU {
private:
    vector<int> parent;
    vector<int> size;

    int components;

public:
    DSU (int n)
    {
        components = n;

        parent.resize(n);
        size.resize(n);

        for (int i = 0; i < n; i++)
        {
            parent[i] = i;
            size[i]   = 1; // One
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
        int root_1 = get_root(node_1); // O(alpha(V))
        int root_2 = get_root(node_2); // O(alpha(V))

        if (root_1 == root_2)
            return false; // We have NOT performed a Merge (i.e. Union)

        if (size[root_1] < size[root_2])
            swap(root_1, root_2);

        parent[root_2] = root_1;
        size[root_1]  += size[root_2];

        --components; // Since we have MERGED two components

        return true; // We have INDEED performed a Merge (i.e. Union)
    }

    bool are_connected(int node_1, int node_2)
    {
        int root_1 = get_root(node_1); // O(alpha(V))
        int root_2 = get_root(node_2); // O(alpha(V))

        return root_1 == root_2;
    }

    int get_size(int root)
    {
        return size[root];
    }
};

class Solution_Brute {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests)
    {
        const int R = restrictions.size();
        const int Q = requests.size();

        vector<bool> result;
        result.reserve(Q); // To prevent repeated reallocations

        DSU dsu(n);

        for (const auto& request : requests)
        {
            const int& u = request[0];
            const int& v = request[1];

            int root_u = dsu.get_root(u);
            int root_v = dsu.get_root(v);

            bool forbidden = false;
            for (const auto& restriction : restrictions)
            {
                const int& x = restriction[0];
                const int& y = restriction[1];

                int root_x = dsu.get_root(x);
                int root_y = dsu.get_root(y);

                if ((root_x == root_u && root_y == root_v) ||
                    (root_x == root_v && root_y == root_u))
                {
                    forbidden = true;
                    break;
                }
            }

            if (forbidden)
            {
                result.push_back(false);
            }
            else
            {
                result.push_back(true);
                dsu.union_components(u, v);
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

/* Time  Complexity: O((N + R) * log(N)  +  Q * alpha(N)) */
/* Space Complexity: O(N + R)                             */
class Solution_Optimal {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests)
    {
        const int Q = requests.size();

        vector<bool> result;
        result.reserve(Q);

        // Each component stores its restricted neighboring components
        vector<unordered_set<int>> umap(n);

        for (const auto& restriction : restrictions)
        {
            const int& x = restriction[0];
            const int& y = restriction[1];

            // bidirectional
            umap[x].insert(y);
            umap[y].insert(x);
        }

        DSU dsu(n);

        for (const auto& request : requests)
        {
            const int& u = request[0];
            const int& v = request[1];

            int root_u = dsu.get_root(u);
            int root_v = dsu.get_root(v);

            if (root_u == root_v)
            {
                result.push_back(true);
                continue;
            }

            // Check whether the two components are restricted
            if (umap[root_u].find(root_v) != umap[root_u].end())
            {
                result.push_back(false);
                continue;
            }

            result.push_back(true);

            // Small-to-large merging
            if (umap[root_u].size() < umap[root_v].size() ||
               (umap[root_u].size() == umap[root_v].size() &&
                dsu.get_size(root_u) < dsu.get_size(root_v)))
            {
                swap(root_u, root_v);
            }

            // Merge the smaller restriction set into the larger one
            for (const int& neighbor : umap[root_v])
            {
                umap[neighbor].erase(root_v);

                umap[neighbor].insert(root_u  );
                umap[root_u  ].insert(neighbor);
            }

            umap[root_v].clear();

            dsu.union_components(root_u, root_v);
        }

        return result;
    }
};
