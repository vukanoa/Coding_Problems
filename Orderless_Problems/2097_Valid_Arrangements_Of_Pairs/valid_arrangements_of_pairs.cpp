/*
    ============
    === HARD ===
    ============

    =================================
    2097) Valid Arrangements of Pairs
    =================================

    ============
    Description:
    ============

    You are given a 0-indexed 2D integer array pairs where pairs[i] = [starti,
    endi]. An arrangement of pairs is valid if for every index i where 1 <= i <
    pairs.length, we have endi-1 == starti.

    Return any valid arrangement of pairs.

    =====
    Note: The inputs will be generated such that there exists a valid
          arrangement of pairs.
    =====

    ===========================================================================
    FUNCTION: vector<vector<int>> validArrangement(vector<vector<int>>& pairs);
    ===========================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: pairs = [[5,1],[4,5],[11,9],[9,4]]
    Output: [[11,9],[9,4],[4,5],[5,1]]
    Explanation:
    This is a valid arrangement since endi-1 always equals starti.
    end0 = 9 == 9 = start1
    end1 = 4 == 4 = start2
    end2 = 5 == 5 = start3

    --- Example 2 ---
    Input: pairs = [[1,3],[3,2],[2,1]]
    Output: [[1,3],[3,2],[2,1]]
    Explanation:
    This is a valid arrangement since endi-1 always equals starti.
    end0 = 3 == 3 = start1
    end1 = 2 == 2 = start2
    The arrangements [[2,1],[1,3],[3,2]] and [[3,2],[2,1],[1,3]] are also valid

    --- Example 3 ---
    Input: pairs = [[1,2],[1,3],[2,1]]
    Output: [[1,2],[2,1],[1,3]]
    Explanation:
    This is a valid arrangement since endi-1 always equals starti.
    end0 = 2 == 2 = start1
    end1 = 1 == 1 = start2


    *** Constraints ***
    1 <= pairs.length <= 10^5
    pairs[i].length == 2
    0 <= starti, endi <= 10^9
    starti != endi
    No two pairs are exactly the same.
    There exists a valid arrangement of pairs.

*/

#include <algorithm>
#include <vector>
#include <unordered_map>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 51.61% */
/* Space Beats: 50.75% */

/* Time  Complexity: O(E) */
/* Space Complexity: O(E) */
class Solution_Hierholzer {
private:
    vector<int> eulerian_path;
    unordered_map<int, vector<int>> adj_list;

    unordered_map<int, int> in_degree;
    unordered_map<int, int> out_degree;

public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs)
    {
        const int E = pairs.size();

        /* Build an Adjacency_List */
        for (const auto& pair: pairs)
        {
            const int from = pair[0];
            const int to   = pair[1];

            adj_list[from].push_back(to); // directed edge

            ++in_degree[to];
            ++out_degree[from];
        }

        int start_node = pairs[0][0]; // default fallback

        /* Find start_node for Eulerian Path */
        for (const auto& [node, vec_nodes] : adj_list)
        {
            if (out_degree[node] - in_degree[node] == 1)
            {
                start_node = node;
                break;
            }
        }

        /* Find Eulerian Path */
        dfs(start_node);

        /* Reverse */
        reverse(eulerian_path.begin(), eulerian_path.end());

        /* Form pairs */
        vector<vector<int>> result;
        result.reserve(E);

        for (int i = 1; i < eulerian_path.size(); i++)
            result.push_back({eulerian_path[i-1], eulerian_path[i]});

        return result;
    }

private:
    void dfs(int node)
    {
        while ( ! adj_list[node].empty())
        {
            int next_node = adj_list[node].back();
            adj_list[node].pop_back();

            dfs(next_node);
        }

        eulerian_path.push_back(node);
    }
};
