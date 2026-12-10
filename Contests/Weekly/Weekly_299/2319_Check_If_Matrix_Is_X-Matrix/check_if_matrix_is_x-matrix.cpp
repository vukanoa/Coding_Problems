/*
    ============
    === EASY ===
    ============

    =================================
    2319) Check if Matrix is X-Matrix
    =================================

    ============
    Description:
    ============

    A square matrix is said to be an X-Matrix if both of the following
    conditions hold:

        + All the elements in the diagonals of the matrix are non-zero.
        + All other elements are 0.

    Given a 2D integer array grid of size n x n representing a square matrix,
    return true if grid is an X-Matrix. Otherwise, return false.

    =======================================================
    FUNCTION: bool checkXMatrix(vector<vector<int>>& grid);
    =======================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: grid = [[2,0,0,1],[0,3,1,0],[0,5,2,0],[4,0,0,2]]
    Output: true
    Explanation: Refer to the diagram above. 
    An X-Matrix should have the green elements (diagonals) be non-zero and the
    red elements be 0. Thus, grid is an X-Matrix.

    --- Example 2 ---
    Input: grid = [[5,7,0],[0,3,1],[0,5,0]]
    Output: false
    Explanation: Refer to the diagram above.
    An X-Matrix should have the green elements (diagonals) be non-zero and the
    red elements be 0. Thus, grid is not an X-Matrix.


    *** Constraints ***
    n == grid.length == grid[i].length
    3 <= n <= 100
    0 <= grid[i][j] <= 10^5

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
/* Space Beats:  14.81% */

/* Time  Complexity: O(RWS * COLS) */
/* Space Complexity: O(1)          */
class Solution {
public:
    bool checkXMatrix(vector<vector<int>>& grid)
    {
        const int ROWS = grid.size();
        const int COLS = grid[0].size();

        for (int row = 0; row < ROWS; row++)
        {
            for (int col = 0; col < COLS; col++)
            {
                if (row == col || (row + col == (ROWS-1))) // diagonal
                {
                    if (grid[row][col] == 0)
                        return false;
                }
                else // Non-diagonal
                {
                    if (grid[row][col] != 0)
                    return false;
                }
            }
        }

        return true;
    }
};
