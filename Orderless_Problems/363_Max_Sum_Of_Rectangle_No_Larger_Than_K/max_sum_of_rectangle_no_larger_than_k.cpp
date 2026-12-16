/*
    ============
    === HARD ===
    ============

    ==========================================
    363) Max Sum of Rectangle no Larger than K
    ==========================================

    ============
    Description:
    ============

    Given an m x n matrix matrix and an integer k, return the max sum of a
    rectangle in the matrix such that its sum is no larger than k.

    It is guaranteed that there will be a rectangle with a sum no larger than
    k.


    ---------------
    -- Follow Up --
    ---------------

        What if the number of rows is much larger than the number of columns?


    ==================================================================
    FUNCTION: int maxSumSubmatrix(vector<vector<int>>& matrix, int k);
    ==================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: matrix = [[1,0,1],[0,-2,3]], k = 2
    Output: 2
    Explanation: Because the sum of the blue rectangle [[0, 1], [-2, 3]] is 2,
                 and 2 is the max number no larger than k (k = 2).

    --- Example 2 ---
    Input: matrix = [[2,2,-1]], k = 3
    Output: 3



    *** Constraints ***
    m == matrix.length
    n == matrix[i].length
    1 <= m, n <= 100
    -100 <= matrix[i][j] <= 100
    -10^5 <= k <= 10^5

*/

#include <climits>
#include <set>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 34.81% */
/* Space Beats: 29.66% */

/* Time Complexity: O(min(M, N)^2 * max(M, N) * log(max(M, N))) */
/* Space Complexity: O(max(M, N))                               */
class Solution {
public:
    int maxSumSubmatrix(vector<vector<int>>& matrix, int k)
    {
        if (matrix.empty())
            return 0;

        const int ROWS = matrix.size();
        const int COLS = matrix[0].size();

        int result = INT_MIN;

        for (int left = 0; left < COLS; left++)
        {
            vector<int> row_sums(ROWS, 0);

            for (int right = left; right < COLS; right++)
            {
                for (int row = 0; row < ROWS; row++)
                    row_sums[row] += matrix[row][right];

                /* Find the maximum subarray sum <= k */
                set<int> prefix_sums;
                prefix_sums.insert(0);

                int prefix_sum = 0;
                int max_subarray_sum = INT_MIN;

                for (const int& sum : row_sums)
                {
                    prefix_sum += sum;

                    auto it = prefix_sums.lower_bound(prefix_sum - k);

                    if (it != prefix_sums.end())
                        max_subarray_sum = max(max_subarray_sum, prefix_sum - *it);

                    prefix_sums.insert(prefix_sum);
                }

                result = max(result, max_subarray_sum);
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

/* Time  Beats: 32.52% */
/* Space Beats: 44.27% */

/* Time Complexity: O(min(M,N)^2 * max(M,N) * log(max(M,N))) */
/* Space Complexity: O(M * N)                                */
class Solution_Follow_Up {
public:
    int maxSumSubmatrix(vector<vector<int>>& matrix, int k)
    {
        const int ROWS = matrix.size();
        const int COLS = matrix[0].size();

        /* Transpose if rows are smaller than columns */
        if (ROWS < COLS)
        {
            vector<vector<int>> transposed_matrix(COLS, vector<int>(ROWS));

            for (int row = 0; row < ROWS; row++)
            {
                for (int col = 0; col < COLS; col++)
                    transposed_matrix[col][row] = matrix[row][col];
            }

            matrix = std::move(transposed_matrix);
        }

        const int M = matrix.size();
        const int N = matrix[0].size();

        int result = INT_MIN;

        for (int left = 0; left < N; left++)
        {
            vector<int> row_sums(M, 0);

            for (int right = left; right < N; right++)
            {
                for (int row = 0; row < M; row++)
                    row_sums[row] += matrix[row][right];

                /* Find the maximum subarray sum <= k */
                set<int> prefix_sums;
                prefix_sums.insert(0);

                int prefix_sum = 0;

                for (const int& sum : row_sums)
                {
                    prefix_sum += sum;

                    auto it = prefix_sums.lower_bound(prefix_sum - k);

                    if (it != prefix_sums.end())
                        result = max(result, prefix_sum - *it);

                    prefix_sums.insert(prefix_sum);
                }
            }
        }

        return result;
    }
};
