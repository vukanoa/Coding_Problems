/*
    ==============
    === MEDIUM ===
    ==============

    ================================
    1202) Smallest String With Swaps
    ================================

    ============
    Description:
    ============

    You are given a string s, and an array of pairs of indices in the string
    pairs where pairs[i] = [a, b] indicates 2 indices(0-indexed) of the string.

    You can swap the characters at any pair of indices in the given pairs any
    number of times.

    Return the lexicographically smallest string that s can be changed to after
    using the swaps.

    ===============================================================================
    FUNCTION: string smallestStringWithSwaps(string s, vector<vector<int>>& pairs);
    ===============================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: s = "dcab", pairs = [[0,3],[1,2]]
    Output: "bacd"
    Explaination:
    Swap s[0] and s[3], s = "bcad"
    Swap s[1] and s[2], s = "bacd"

    --- Example 2 ---
    Input: s = "dcab", pairs = [[0,3],[1,2],[0,2]]
    Output: "abcd"
    Explaination:
    Swap s[0] and s[3], s = "bcad"
    Swap s[0] and s[2], s = "acbd"
    Swap s[1] and s[2], s = "abcd"

    --- Example 3 ---
    Input: s = "cba", pairs = [[0,1],[1,2]]
    Output: "abc"
    Explaination:
    Swap s[0] and s[1], s = "bca"
    Swap s[1] and s[2], s = "bac"
    Swap s[0] and s[1], s = "abc"


    *** Constraints ***
    1 <= s.length <= 10^5
    0 <= pairs.length <= 10^5
    0 <= pairs[i][0], pairs[i][1] < s.length
    s only contains lower case English letters.

*/

#include <algorithm>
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

/* Time  Beats: 99.54% */
/* Space Beats: 72.79% */

/* Time  Complexity: O(V * logV  +  E * alpha(V)) */
/* Space Complexity: O(N)                         */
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
            size[i]   = 1;
        }
    }

    int get_root(int node)
    {
        while (node != parent[node])
        {
            /* Inverse Ackerman function, <= 5 for ALL practical inputs */
            parent[node] = parent[parent[node]]; // O(alpha(V)) --> O(1)

            node = parent[node];
        }

        return node;
    }

    bool union_components(int node_1, int node_2)
    {
        int root_1 = get_root(node_1); // O(alpha(V)) --> O(1)
        int root_2 = get_root(node_2); // O(alpha(V)) --> O(1)

        if (root_1 == root_2) // They're alreayd within the same component
            return false; // WE have NOT perform a MERGE (i.e. "Union")

        parent[root_2] = root_1;
        size[root_1]  += size[root_2];

        --components; // SInce we have merged 2 components into 1

        return true; // We have INDEED perorm a MERGE (i.e. "Union")
    }

    int number_of_components()
    {
        return components;
    }

    bool are_connected(int node_1, int node_2)
    {
        int root_1 = get_root(node_1); // O(alpha(V)) --> O(1)
        int root_2 = get_root(node_2); // O(alpha(V)) --> O(1)

        return root_1 == root_2;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs)
    {
        const int N = s.size();

        const int V = N;
        const int E = pairs.size();


        DSU dsu(N);

        for (const auto& pair : pairs)
        {
            const int& a = pair[0];
            const int& b = pair[1];

            // Union
            dsu.union_components(a, b);
        }

        unordered_map<int, vector<char>> letters_of_group;

        for (int i = 0; i < N; i++)
        {
            int group = dsu.get_root(i);
            letters_of_group[group].push_back(s[i]);
        }

        for (auto& [group, letters] : letters_of_group)
            sort(letters.begin(), letters.end(), greater<char>()); // sort DESC

        for (int i = 0; i < N; i++)
        {
            int group = dsu.get_root(i);

            s[i] = letters_of_group[group].back();
            letters_of_group[group].pop_back();
        }

        return s;
    }
};
