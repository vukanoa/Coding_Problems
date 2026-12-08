/*
    ==============
    === MEDIUM ===
    ==============

    ==================================================
    4136) Minimum Operations to Make Array Palindromic
    ==================================================

    ============
    Description:
    ============

    You are given an integer array nums.

    You may perform the following operation any number of times, including zero
    times:

    Choose two integers x and y, and replace every occurrence of x in nums with
    y.

    Return the minimum number of operations required to transform nums into a
    palindromic array.

    ===============================================
    FUNCTION: int minOperations(vector<int>& nums);
    ===============================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [1,2,3,3,1,4]
    Output: 2
    Explanation:
    One sequence of operations to transform nums into a palindromic array is:
        Choose x = 1 and y = 4 to transform nums into [4, 2, 3, 3, 4, 4].
        Choose x = 2 and y = 4 to transform nums into [4, 4, 3, 3, 4, 4], which
        is a palindromic array.

    --- Example 2 ---
    Input: nums = [1,2,3,4,5]
    Output: 2
    Explanation:
    One sequence of operations to transform nums into a palindromic array is:
        Choose x = 1 and y = 5 to transform nums into [5, 2, 3, 4, 5].
        Choose x = 4 and y = 2 to transform nums into [5, 2, 3, 2, 5], which is
        a palindromic array.


    *** Constraints ***
    Input: nums = [3,4,3]
    Output: 0
    Explanation:
    nums is already a palindromic array.

*/

#include <unordered_map>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 64.40% */
/* Space Beats: 47.84% */

/* Time  Complexity: O(N * alpha(N)) */
/* Space Complexity: O(N)            */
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

    int find_root(int node)
    {
        while (node != parent[node])
        {
            /* Inverse Ackerman function, <= 5 for all practical Inputs */
            parent[node] = parent[parent[node]]; // O(alpha(V)) --> O(1)

            node = parent[node];
        }

        return node;
    }

    bool union_components(int node_1, int node_2)
    {
        int root_1 = find_root(node_1); // O(alpha(V)) --> O(1)
        int root_2 = find_root(node_2); // O(alpha(V)) --> O(1)

        if (root_1 == root_2)
            return false; // We have NOT performed a MERGE (i.e. "Union")

        if (size[root_1] < size[root_2])
            swap(root_1, root_2);

        parent[root_2] = root_1;
        size[root_1]  += size[root_2];
        
        --components;

        return true; // We have INDEED perfomed a MERGE (i.e. "Union")
    }

    int number_of_components()
    {
        return components;
    }

    bool are_connected(int node_1, int node_2)
    {
        int root_1 = find_root(node_1);
        int root_2 = find_root(node_2);

        return root_1 == root_2;
    }
};

class Solution {
public:
    int minOperations(vector<int>& nums)
    {
        const int N = nums.size();
        int result = 0;

        unordered_map<int, int> val_to_idx;
        for (int i = 0; i < N; i++)
        {
            if (val_to_idx.find(nums[i]) == val_to_idx.end())
                val_to_idx[nums[i]] = val_to_idx.size();
        }

        const int SIZE = val_to_idx.size();
        DSU dsu(SIZE);

        for (int i = 0; i < N/2; i++)
        {
            int val_L = nums[i];
            int val_R = nums[N-1 - i];

            if (val_L == val_R)
                continue;

            if (dsu.union_components(val_to_idx[val_L], val_to_idx[val_R]))
                ++result;
        }

        return result;
    }
};
