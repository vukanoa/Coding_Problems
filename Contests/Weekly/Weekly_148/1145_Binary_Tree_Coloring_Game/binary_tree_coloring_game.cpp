/*
    ==============
    === MEDIUM ===
    ==============

    ===============================
    1145) Binary Tree Coloring Game
    ===============================

    ============
    Description:
    ============

    Two players play a turn based game on a binary tree. We are given the root
    of this binary tree, and the number of nodes n in the tree. n is odd, and
    each node has a distinct value from 1 to n.

    Initially, the first player names a value x with 1 <= x <= n, and the
    second player names a value y with 1 <= y <= n and y != x. The first player
    colors the node with value x red, and the second player colors the node
    with value y blue.

    Then, the players take turns starting with the first player. In each turn,
    that player chooses a node of their color (red if player 1, blue if player
    2) and colors an uncolored neighbor of the chosen node (either the left
    child, right child, or parent of the chosen node.)

    If (and only if) a player cannot choose such a node in this way, they must
    pass their turn. If both players pass their turn, the game ends, and the
    winner is the player that colored more nodes.

    You are the second player. If it is possible to choose such a y to ensure
    you win the game, return true. If it is not possible, return false.

    ==================================================================
    FUNCTION: bool btreeGameWinningMove(TreeNode* root, int n, int x);
    ==================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: root = [1,2,3,4,5,6,7,8,9,10,11], n = 11, x = 3
    Output: true
    Explanation: The second player can choose the node with value 2.

    --- Example 2 ---
    Input: root = [1,2,3], n = 3, x = 1
    Output: false


    *** Constraints ***
    The number of nodes in the tree is n.
    1 <= x <= n <= 100
    n is odd.
    1 <= Node.val <= n
    All the values of the tree are unique.

*/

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

/*
    ------------
    --- IDEA ---
    ------------

    Every 'x' node is connect to AT MOST 3 nodes, its left, right and parent
    node.

    Therefore, we consider each of those immediate neighbors of 'x' to be the
    roots of new subtrees.

    Then, we simply count the number of components within each subtree. If the
    number of components is GREATER than n/2, then that means we as a 2nd
    player can pick that starting node as our root and always end up winning.

*/

/* Time  Beats: 2.52% */
/* Space Beats: 5.03% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
private:
    vector<vector<int>> adj_list;

public:
    bool btreeGameWinningMove(TreeNode* root, int n, int x)
    {
        if (n == 1)
            return false;

        adj_list.assign(n + 1, vector<int>());
        dfs(root);

        vector<int> component_sizes;
        for (const int& neighbor : adj_list[x])
        {
            int comp_size = 0;
            get_size(neighbor, x, comp_size);

            component_sizes.push_back(comp_size);
        }

        for (const int& comp_size : component_sizes)
        {
            if (comp_size > n / 2)
                return true;
        }

        return false;
    }

private:
    void dfs(TreeNode* root)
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

        dfs(root->left);
        dfs(root->right);
    }

    void get_size(int node, int parent, int& component_size)
    {
        ++component_size;

        for (const int& neighbor : adj_list[node])
        {
            if (neighbor == parent)
                continue;

            get_size(neighbor, node, component_size);
        }
    }
};
