/*
    ==============
    === MEDIUM ===
    ==============

    ==================================
    4135) Minimum Steps to Target Cell
    ==================================

    ============
    Description:
    ============

    You are given a 2D integer array grid of size m × n and an integer array
    target of length 2, where target = [tr, tc] represents the target cell.

    Each cell (r, c) has four directions: Up, Down, Left, and Right. An open
    direction indicates a side of the cell through which movement is allowed,
    while a closed direction prevents movement. These directions are defined by
    a 4-bit integer mask grid[r][c], where a set bit indicates that the
    direction is open:

    Bit Position    Value    Direction
         0            1         Up
         1            2         Right
         2            4         Down
         3            8         Left

    You can move from a cell to an adjacent cell through an open direction. For
    any two adjacent cells, their shared side is either open in both cells or
    closed in both cells.

    You can enter the grid only through a boundary cell that has an open
    direction pointing outside the grid. Entering the grid or moving between
    adjacent cells costs 1 step.

    Return the minimum number of steps required to reach cell target, or -1 if
    it cannot be reached.

    ===============================================================================
    FUNCTION: int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target);
    ===============================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: grid = [[3,12,0],[0,3,8]], target = [1,2]
    Output: 4
    Explanation:
    The open directions for relevant cells along the path are:
        grid[0][0] = 3 (0011) → Up, Right. Because row 0 is the top boundary,
                                           the Up direction points outside the
                                           grid, allowing an entrance here.
        grid[0][1] = 12 (1100) → Down, Left.
        grid[1][1] = 3 (0011) → Up, Right.
        grid[1][2] = 8 (1000) → Left.
    The optimal path to reach target = [1, 2] is:
        Enter cell (0, 0) from outside through its Up opening (1 step).
        Move Right to cell (0, 1) (1 step).
        Move Down to cell (1, 1) (1 step).
        Move Right to cell (1, 2) (1 step).
    Thus, the answer is 4.


    --- Example 2 ---
    Input: grid = [[6,12],[3,9]], target = [1,1]
    Output: -1
    Explanation:
    The open directions for each cell are:
        grid[0][0] = 6 (0110) → Right, Down.
        grid[0][1] = 12 (1100) → Down, Left.
        grid[1][0] = 3 (0011) → Up, Right.
        grid[1][1] = 9 (1001) → Up, Left.
    All open directions connect adjacent cells, and none point outside the
    grid. With no valid entrance, the target cell cannot be reached.


    --- Example 3 ---
    Input: grid = [[1]], target = [0,0]
    Output: 1
    Explanation:
    Cell (0, 0) has value 1 (Up direction). Because row 0 is the top boundary,
    this direction points outside the grid. Entering directly into this cell
    reaches the target in 1 step.


    *** Constraints ***
    1 <= m == grid.length, n == grid[i].length <= 1000
    1 <= m * n <= 10^5
    0 <= grid[r][c] <= 15
    target = [tr, tc]
    0 <= tr < m
    0 <= tc < n
    For any two adjacent cells, their shared side is either open in both cells
    or closed in both cells.

*/

#include <climits>
#include <queue>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    Instead of trying to see what is the minimum amount of steps from any "open
    edge cells" to target cell, we do the opposite:

    Start from the TARGET cell and then do a classic BFS until you EXIT the
    grid. In oher words, anytime you go outside the bounds of the grid--you
    found your MINIMUM amount of steps.

    No need for complicating it with "Multi-source" BFS approaches.

*/

/* Time  Beats: 100.00% */
/* Space Beats: 100.00% */

/* Time  Complexity: O(N) */
/* Space Complexity: O(N) */
class Solution {
private:
    static constexpr int UP    = 1 << 0;
    static constexpr int RIGHT = 1 << 1;
    static constexpr int DOWN  = 1 << 2;
    static constexpr int LEFT  = 1 << 3;
    
public:
    int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target)
    {
        const int ROWS = grid.size();
        const int COLS = grid[0].size();
        int result = INT_MAX;

        int tr = target[0];
        int tc = target[1];

        vector<vector<bool>> visited(ROWS, vector<bool>(COLS, false));
        visited[tr][tc] = true;

        int steps = 1;

        queue<pair<int,int>> queue;
        queue.push( {tr, tc} );

        while ( ! queue.empty())
        {
            int size = queue.size();

            while (size > 0)
            {
                auto [row, col] = queue.front();
                queue.pop();

                if (grid[row][col] & UP)
                {
                    if (row-1 < 0)
                        return steps;

                    if ( ! visited[row-1][col])
                    {
                        visited[row-1][col] = true;
                        queue.push( {row-1, col} );
                    }
                }

                if (grid[row][col] & RIGHT)
                {
                    if (col+1 == COLS)
                        return steps;

                    if ( ! visited[row][col+1])
                    {
                        visited[row][col+1] = true;
                        queue.push( {row, col+1} );
                    }
                }

                if (grid[row][col] & DOWN)
                {
                    if (row+1 == ROWS)
                        return steps;

                    if ( ! visited[row+1][col])
                    {
                        visited[row+1][col] = true;
                        queue.push( {row+1, col} );
                    }
                }

                if (grid[row][col] & LEFT)
                {
                    if (col-1 < 0)
                        return steps;

                    if ( ! visited[row][col-1])
                    {
                        visited[row][col-1] = true;
                        queue.push( {row, col-1} );
                    }
                }

                // Decrement
                --size;
            }

            ++steps;
        }

        return result == INT_MAX ? -1 : result;
    }
};
