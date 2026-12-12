/*
    ==============
    === MEDIUM ===
    ==============

    ================================================
    497) Random Points in Non-Overlapping Rectangles
    ================================================

    ============
    Description:
    ============


    You are given an array of non-overlapping axis-aligned rectangles rects
    where rects[i] = [ai, bi, xi, yi] indicates that (ai, bi) is the
    bottom-left corner point of the ith rectangle and (xi, yi) is the top-right
    corner point of the ith rectangle. Design an algorithm to pick a random
    integer point inside the space covered by one of the given rectangles. A
    point on the perimeter of a rectangle is included in the space covered by
    the rectangle.

    + Any integer point inside the space covered by one of the given rectangles
      should be equally likely to be returned.

    Note that an integer point is a point that has integer coordinates.

    Implement the Solution class:

        + Solution(int[][] rects) Initializes the object with the given
          rectangles rects.

        + int[] pick() Returns a random integer point [u, v] inside the space
          covered by one of the given rectangles.

    ===============================
    CLASS::  
    class Solution {
    public:
        Solution(vector<vector<int>>& rects) {
            
        }
        
        vector<int> pick() {
            
        }
    };
    ===============================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input
    ["Solution", "pick", "pick", "pick", "pick", "pick"]
    [[[[-2, -2, 1, 1], [2, 2, 4, 6]]], [], [], [], [], []]
    Output
    [null, [1, -2], [1, -1], [-1, -2], [-2, -2], [0, 0]]

    Explanation
    Solution solution = new Solution([[-2, -2, 1, 1], [2, 2, 4, 6]]);
    solution.pick(); // return [1, -2]
    solution.pick(); // return [1, -1]
    solution.pick(); // return [-1, -2]
    solution.pick(); // return [-2, -2]
    solution.pick(); // return [0, 0]


    *** Constraints ***
    1 <= rects.length <= 100
    rects[i].length == 4
    -10^9 <= ai < xi <= 10^9
    -10^9 <= bi < yi <= 10^9
    xi - ai <= 2000
    yi - bi <= 2000
    All the rectangles do not overlap.
    At most 10^4 calls will be made to pick.

*/

#include <algorithm>
#include <cstdlib>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 30.43% */
/* Space Beats: 15.09% */

/* Time  Complexity: O(logN) */
/* Space Complexity: O(N)    */
class Solution {
public:
    vector<int> vec;
    vector<vector<int>> rects;

    Solution(vector<vector<int>> rects)
    {
        this->rects = rects;

        int total_area = 0;
        for (auto& rect : rects)
        {
            total_area += area(rect);

            vec.push_back(total_area);
        }
    }
    
    vector<int> pick()
    {
        int rnd = rand() % vec.back(); // random rectangle

        auto iter = upper_bound(vec.begin(), vec.end(), rnd);
        int idx   = iter - vec.begin();
        
        // Pick a random point in rects[idx]
        auto rect = rects[idx];
        int x = rand() % (rect[2] - rect[0] + 1) + rect[0];
        int y = rand() % (rect[3] - rect[1] + 1) + rect[1];

        return {x, y};
    }

private:
    int area(vector<int>& rect)
    {
        return (rect[2] - rect[0] + 1) * (rect[3] - rect[1] + 1);
    }
};
