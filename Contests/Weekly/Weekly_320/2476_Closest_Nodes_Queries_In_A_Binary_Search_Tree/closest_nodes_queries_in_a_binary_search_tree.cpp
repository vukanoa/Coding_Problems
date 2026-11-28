/*
    ==============
    === MEDIUM ===
    ==============

    ===================================================
    2476) Closest Nodes Queries in a Binary Search Tree
    ===================================================

    ============
    Description:
    ============

    You are given the root of a binary search tree and an array queries of size
    n consisting of positive integers.

    Find a 2D array answer of size n where answer[i] = [mini, maxi]:

        + mini is the largest value in the tree that is smaller than or equal
          to queries[i]. If a such value does not exist, add -1 instead.

        + maxi is the smallest value in the tree that is greater than or equal
          to queries[i]. If a such value does not exist, add -1 instead.

    Return the array answer.

    =================================================================================
    FUNCTION: vector<vector<int>> closestNodes(TreeNode* root, vector<int>& queries);
    =================================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: root = [6,2,13,1,4,9,15,null,null,null,null,null,null,14], queries = [2,5,16]
    Output: [[2,2],[4,6],[15,-1]]
    Explanation: We answer the queries in the following way:
    - The largest number that is smaller or equal than 2 in the tree is 2, and the smallest number that is greater or equal than 2 is still 2. So the answer for the first query is [2,2].
    - The largest number that is smaller or equal than 5 in the tree is 4, and the smallest number that is greater or equal than 5 is 6. So the answer for the second query is [4,6].
    - The largest number that is smaller or equal than 16 in the tree is 15, and the smallest number that is greater or equal than 16 does not exist. So the answer for the third query is [15,-1].

    --- Example 2 ---
    Input: root = [4,null,9], queries = [3]
    Output: [[-1,4]]
    Explanation: The largest number that is smaller or equal to 3 in the tree
    does not exist, and the smallest number that is greater or equal to 3 is 4.
    So the answer for the query is [-1,4].


    *** Constraints ***
    The number of nodes in the tree is in the range [2, 10^5].
    1 <= Node.val <= 10^6
    n == queries.length
    1 <= n <= 10^5
    1 <= queries[i] <= 10^6

*/

#include <vector>
using namespace std;

/**
 * Definition for a binary tree node.
 */
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};




/*
    ------------
    --- IDEA ---
    ------------

    Traverse the Tree in an INORDER way and populate "nums".

    Then do basic Binary Search for each query.

*/

/* Time  Beats: 76.82% */
/* Space Beats: 91.06% */

/* Time  Complexity: O(N * logN) */
/* Space Complexity: O(N)        */
class Solution {
public:
    vector<vector<int>> closestNodes(TreeNode* root, vector<int>& queries)
    {
        const int Q = queries.size();
        vector<vector<int>> answer(Q, vector<int>(2, -1));
        
        vector<int> nums;
        nums.reserve(1e5 + 1); // To prevent repeated reallocations

        /* Inorder Traversal */
        dfs(root, nums);

        for (int i = 0; i < Q; i++)
        {
            auto iter = lower_bound(nums.begin(), nums.end(), queries[i]); 

            auto it_min = iter;
            auto it_max = iter;

            if (it_min == nums.end())
            {
                --it_min;
                answer[i][0] = *it_min;
            }
            else
            {
                if (*it_min == queries[i])
                    answer[i][0] = *it_min;
                else if (it_min != nums.begin())
                    answer[i][0] = *prev(it_min);
            }


            if (it_max != nums.end())
                answer[i][1] = *it_max;
        }


        return answer;
    }

private:
    // inorder DFS
    void dfs(TreeNode* root, vector<int>& nums)
    {
        if ( ! root)
            return;
        
        dfs(root->left , nums);
        nums.push_back(root->val);
        dfs(root->right, nums);
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    Same idea sa above, but cleaner implementation.

*/

/* Time  Beats: 76.82% */
/* Space Beats: 91.06% */

/* Time  Complexity: O(N * logN) */
/* Space Complexity: O(N)        */
class Solution_Cleaner_Implementation {
public:
    vector<vector<int>> closestNodes(TreeNode* root, vector<int>& queries)
    {
        vector<vector<int>> result;

        /* DFS */
        vector<int> nums;
        dfs(root, nums);

        for (const int& q : queries)
        {
            auto it = lower_bound(nums.begin(), nums.end(), q);

            if (it != nums.end() && *it == q)
                result.push_back( {q, q} );
            else
                result.push_back( {it == nums.begin() ? -1 : *prev(it),
                                   it == nums.end()   ? -1 : *it} );
        }

        return result;
    }

private:

    // inorder DFS
    void dfs(TreeNode* root, vector<int>& nums)
    {
        if ( ! root)
            return;
        
        dfs(root->left , nums);
        nums.push_back(root->val);
        dfs(root->right, nums);
    }
};
