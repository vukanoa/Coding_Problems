/*
    ==============
    === MEDIUM ===
    ==============

    =================================
    1992) Find All Groups of Farmland
    =================================

    ============
    Description:
    ============

    You are given a 0-indexed m x n binary matrix land where a 0 represents a
    hectare of forested land and a 1 represents a hectare of farmland.

    To keep the land organized, there are designated rectangular areas of
    hectares that consist entirely of farmland. These rectangular areas are
    called groups. No two groups are adjacent, meaning farmland in one group is
    not four-directionally adjacent to another farmland in a different group.

    land can be represented by a coordinate system where the top left corner of
    land is (0, 0) and the bottom right corner of land is (m-1, n-1). Find the
    coordinates of the top left and bottom right corner of each group of
    farmland. A group of farmland with a top left corner at (r1, c1) and a
    bottom right corner at (r2, c2) is represented by the 4-length array [r1,
    c1, r2, c2].

    Return a 2D array containing the 4-length arrays described above for each
    group of farmland in land. If there are no groups of farmland, return an
    empty array. You may return the answer in any order.

    ======================================================================
    FUNCTION: vector<vector<int>> findFarmland(vector<vector<int>>& land);
    ======================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: land = [[1,0,0],[0,1,1],[0,1,1]]
    Output: [[0,0,0,0],[1,1,2,2]]
    Explanation:
    The first group has a top left corner at land[0][0] and a bottom right corner at land[0][0].
    The second group has a top left corner at land[1][1] and a bottom right corner at land[2][2].

    --- Example 2 ---
    Input: land = [[1,1],[1,1]]
    Output: [[0,0,1,1]]
    Explanation:
    The first group has a top left corner at land[0][0] and a bottom right corner at land[1][1].

    --- Example 3 ---
    Input: land = [[0]]
    Output: []
    Explanation:
    There are no groups of farmland.


    *** Constraints ***
    m == land.length
    n == land[i].length
    1 <= m, n <= 300
    land consists of only 0's and 1's.
    Groups of farmland are rectangular in shape.

*/

#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 79.94% */
/* Space Beats: 90.81% */

/* Time  Complexity: O(ROWS * COLS) */
/* Space Complexity: O(1)           */ // Excluding "result"
class Solution_Greedy {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land)
    {
        const int ROWS = land.size();
        const int COLS = land[0].size();

        vector<vector<int>> result;

        for (int row = 0; row < ROWS; row++)
        {
            for (int col = 0; col < COLS; col++)
            {
                if (land[row][col] == 1
                    &&
                    (row == 0 || land[row-1][col  ] == 0) &&
                    (col == 0 || land[row  ][col-1] == 0))
                {
                    int& start_row = row;
                    int& start_col = col;

                    int end_row = row;
                    int end_col = col;
    
                    while (end_col+1 < COLS && land[row][end_col+1] == 1)
                        ++end_col;
    
                    while (end_row+1 < ROWS && land[end_row+1][col] == 1)
                        ++end_row;
    
                    result.push_back( {start_row, start_col, end_row, end_col} );
                }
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

/* Time  Beats: 74.65% */
/* Space Beats: 82.73% */

/* Time  Complexity: O(ROWS * COLS) */
/* Space Complexity: O(1)           */ // Excluding the "result"
class Solution_DFS {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land)
    {
        const int ROWS = land.size();
        const int COLS = land[0].size();

        vector<vector<int>> result;

        for (int row = 0; row < ROWS; row++)
        {
            for (int col = 0; col < COLS; col++)
            {
                if (land[row][col] == 1)
                {
                    int& start_row = row;
                    int& start_col = col;

                    int end_row = row;
                    int end_col = col;

                    dfs(row, col, start_row, start_col, end_row, end_col, land);

                    result.push_back( {start_row, start_col, end_row, end_col} );
                }
            }
        }

        // Restore original "land" grid
        for (int row = 0; row < ROWS; row++)
        {
            for (int col = 0; col < COLS; col++)
            {
                if (land[row][col] == 2)
                    land[row][col] = 1;
            }
        }

        return result;
    }

private:
    void dfs(int row, int col, int& start_row, int& start_col, int& end_row, int& end_col, vector<vector<int>>& land)
    {
        const int ROWS = land.size();
        const int COLS = land[0].size();

        if (row < 0 || col < 0 || row >= ROWS || col >= COLS)
            return;

        if (land[row][col] != 1)
            return;

        land[row][col] = 2; // Visited farmland

        start_row = min(start_row, row);
        start_col = min(start_col, col);
        end_row = max(end_row, row);
        end_col = max(end_col, col);

        dfs(row+1, col, start_row, start_col, end_row, end_col, land); // Down
        dfs(row, col+1, start_row, start_col, end_row, end_col, land); // Right
    }
};
