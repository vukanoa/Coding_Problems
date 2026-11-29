/*
    ==============
    === MEDIUM ===
    ==============

    ================================================
    2477) Minimum Fuel Cost to Report to the Capital
    ================================================

    ============
    Description:
    ============

    There is a tree (i.e., a connected, undirected graph with no cycles)
    structure country network consisting of n cities numbered from 0 to n - 1
    and exactly n - 1 roads. The capital city is city 0. You are given a 2D
    integer array roads where roads[i] = [ai, bi] denotes that there exists a
    bidirectional road connecting cities ai and bi.

    There is a meeting for the representatives of each city. The meeting is in
    the capital city.

    There is a car in each city. You are given an integer seats that indicates
    the number of seats in each car.

    A representative can use the car in their city to travel or change the car
    and ride with another representative. The cost of traveling between two
    cities is one liter of fuel.

    Return the minimum number of liters of fuel to reach the capital city.

    ===========================================================================
    FUNCTION: long long minimumFuelCost(vector<vector<int>>& roads, int seats);
    ===========================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---

              2
             /
            0
           / \
          1   3

    Input: roads = [[0,1],[0,2],[0,3]], seats = 5
    Output: 3
    Explanation:
    - Representative1 goes directly to the capital with 1 liter of fuel.
    - Representative2 goes directly to the capital with 1 liter of fuel.
    - Representative3 goes directly to the capital with 1 liter of fuel.
    It costs 3 liters of fuel at minimum.
    It can be proven that 3 is the minimum number of liters of fuel needed.


    --- Example 2 ---

              3
             / \
            1   2
             \
              0
             / \
            4   5
           /
          6

    Input: roads = [[3,1],[3,2],[1,0],[0,4],[0,5],[4,6]], seats = 2
    Output: 7
    Explanation:
    - Representative2 goes directly to city 3 with 1 liter of fuel.
    - Representative2 and representative3 go together to city 1 with 1 liter of
      fuel.
    - Representative2 and representative3 go together to the capital with 1
      liter of fuel.
    - Representative1 goes directly to the capital with 1 liter of fuel.
    - Representative5 goes directly to the capital with 1 liter of fuel.
    - Representative6 goes directly to city 4 with 1 liter of fuel.
    - Representative4 and representative6 go together to the capital with 1
      liter of fuel.
    It costs 7 liters of fuel at minimum.
    It can be proven that 7 is the minimum number of liters of fuel needed.



    --- Example 3 ---
    Input: roads = [], seats = 1
    Output: 0
    Explanation: No representatives need to travel to the capital city.


    *** Constraints ***
    1 <= n <= 10^5
    roads.length == n - 1
    roads[i].length == 2
    0 <= ai, bi < n
    ai != bi
    roads represents a valid tree.
    1 <= seats <= 10^5

*/


#include <cmath>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 58.97% */
/* Space Beats: 52.35% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
public:
    long long minimumFuelCost(vector<vector<int>>& roads, int seats)
    {
        const int n = roads.size() + 1;
        long long result = 0LL;

        vector<vector<int>> adj_list(n, vector<int>());
        for (const auto& road : roads)
        {
            const int& a = road[0];
            const int& b = road[1];

            // bidirectional
            adj_list[a].push_back(b);
            adj_list[b].push_back(a);
        }

        for (const int& child : adj_list[0])
        {
            int representatives = dfs(child, 0, seats, adj_list, result);
            int cars_from_child = static_cast<int>( ceil(1.0 * representatives / seats) );

            result += cars_from_child;
        }

        return result;
    }

private:
    int dfs(int node, int parent, int seats, vector<vector<int>>& adj_list, long long& result)
    {
        if (adj_list[node].size() == 1) // It's a LEAF node (i.e. connected ONLY to its parent)
            return 1;


        // From all nodes from its subtrees + 1 (i.e. current_node)
        int total_representatives = 0;

        for (const int& neighbor : adj_list[node])
        {
            if (neighbor == parent)
                continue;

            const int& child = neighbor; // For better readability

            int representatives = dfs(child, node, seats, adj_list, result);
            int cars_from_child = static_cast<int>( ceil(1.0 * representatives / seats) );

            result += 1LL * cars_from_child;

            total_representatives += representatives;
        }

        return total_representatives + 1; // +1 for the representative from the CURRENT node
    }
};
