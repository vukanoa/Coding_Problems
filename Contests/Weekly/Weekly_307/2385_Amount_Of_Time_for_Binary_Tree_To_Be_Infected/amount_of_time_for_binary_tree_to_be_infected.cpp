/*
    ==============
    === MEDIUM ===
    ==============

    ===================================================
    2385) Amount of Time for Binary Tree to be Infected
    ===================================================

    ============
    Description:
    ============

    You are given the root of a binary tree with unique values, and an integer
    start. At minute 0, an infection starts from the node with value start.

    Each minute, a node becomes infected if:

        + The node is currently uninfected.
        + The node is adjacent to an infected node.

    Return the number of minutes needed for the entire tree to be infected.

    ======================================================
    FUNCTION: int amountOfTime(TreeNode* root, int start);
    ======================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: root = [1,5,3,null,4,10,6,9,2], start = 3
    Output: 4
    Explanation: The following nodes are infected during:
    - Minute 0: Node 3
    - Minute 1: Nodes 1, 10 and 6
    - Minute 2: Node 5
    - Minute 3: Node 4
    - Minute 4: Nodes 9 and 2
    It takes 4 minutes for the whole tree to be infected so we return 4.

    --- Example 2 ---
    Input: root = [1], start = 1
    Output: 0
    Explanation: At minute 0, the only node in the tree is infected so we
                 return 0.


    *** Constraints ***
    The number of nodes in the tree is in the range [1, 10^5].
    1 <= Node.val <= 10^5
    Each node has a unique value.
    A node with a value of start exists in the tree.

*/

#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

// Definition for a binary tree node.
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

/* Time  Beats: 18.27% */
/* Space Beats: 16.42% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
public:
    int amountOfTime(TreeNode* root, int start)
    {
        /* Build an Adjacency List */
        unordered_map<int, vector<int>> adj_list;
        dfs(root, adj_list);


        /* BFS */
        queue<int> queue;
        queue.push(start);

        unordered_set<int> visited;
        visited.insert(start);

        int minutes = -1;
        while ( ! queue.empty())
        {
            int size = queue.size();
            
            while (size > 0)
            {
                int node = queue.front();
                queue.pop();

                for (const int& neighbor : adj_list[node])
                {
                    if (visited.count(neighbor))
                        continue;
    
                    visited.insert(neighbor);
                    queue.push(neighbor);
                }
    
                // decrement
                --size;
            }
            
            ++minutes;
        }


        return minutes;
    }

private:
    void dfs(TreeNode* root, unordered_map<int, vector<int>>& adj_list)
    {
        if ( ! root)
            return;

        if (root->left)
        {
            adj_list[root->val].push_back(root->left->val);
            adj_list[root->left->val].push_back(root->val);
        }

        if (root->right)
        {
            adj_list[root->val].push_back(root->right->val);
            adj_list[root->right->val].push_back(root->val);
        }
        
        dfs(root->left,  adj_list);
        dfs(root->right, adj_list);
    }
};
