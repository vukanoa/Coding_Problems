/*
    ============
    === HARD ===
    ============

    ===============================================
    3594) Minimum Time to Transport All Individuals
    ===============================================

    ============
    Description:
    ============

    You are given n individuals at a base camp who need to cross a river to
    reach a destination using a single boat. The boat can carry at most k
    people at a time. The trip is affected by environmental conditions that
    vary cyclically over m stages.

    Each stage j has a speed multiplier mul[j]:

        If mul[j] > 1, the trip slows down.
        If mul[j] < 1, the trip speeds up.

    Each individual i has a rowing strength represented by time[i], the time
    (in minutes) it takes them to cross alone in neutral conditions.

    Rules:

        + A group g departing at stage j takes time equal to the maximum
          time[i] among its members, multiplied by mul[j] minutes to reach the
          destination.

        + After the group crosses the river in time d, the stage advances by
          floor(d) % m steps.

        + If individuals are left behind, one person must return with the boat.
          Let r be the index of the returning person, the return takes time[r]
          × mul[current_stage], defined as return_time, and the stage advances
          by floor(return_time) % m.

    Return the minimum total time required to transport all individuals. If it
    is not possible to transport all individuals to the destination, return -1.

    ======================================================================================
    FUNCTION: double minTime(int n, int k, int m, vector<int>& time, vector<double>& mul);
    ======================================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: n = 1, k = 1, m = 2, time = [5], mul = [1.0,1.3]
    Output: 5.00000
    Explanation:
        Individual 0 departs from stage 0, so crossing time = 5 × 1.00 = 5.00 minutes.
        All team members are now at the destination. Thus, the total time taken is 5.00 minutes.

    --- Example 2 ---
    Input: n = 3, k = 2, m = 3, time = [2,5,8], mul = [1.0,1.5,0.75]
    Output: 14.50000
    Explanation:
    The optimal strategy is:
        Send individuals 0 and 2 from the base camp to the destination from stage 0. The crossing time is max(2, 8) × mul[0] = 8 × 1.00 = 8.00 minutes. The stage advances by floor(8.00) % 3 = 2, so the next stage is (0 + 2) % 3 = 2.
        Individual 0 returns alone from the destination to the base camp from stage 2. The return time is 2 × mul[2] = 2 × 0.75 = 1.50 minutes. The stage advances by floor(1.50) % 3 = 1, so the next stage is (2 + 1) % 3 = 0.
        Send individuals 0 and 1 from the base camp to the destination from stage 0. The crossing time is max(2, 5) × mul[0] = 5 × 1.00 = 5.00 minutes. The stage advances by floor(5.00) % 3 = 2, so the final stage is (0 + 2) % 3 = 2.
        All team members are now at the destination. The total time taken is 8.00 + 1.50 + 5.00 = 14.50 minutes.

    --- Example 3 ---
    Input: n = 2, k = 1, m = 2, time = [10,10], mul = [2.0,2.0]
    Output: -1.00000
    Explanation:
        Since the boat can only carry one person at a time, it is impossible to transport both individuals as one must always return. Thus, the answer is -1.00.


    *** Constraints ***
    1 <= n == time.length <= 12
    1 <= k <= 5
    1 <= m <= 5
    1 <= time[i] <= 100
    m == mul.length
    0.5 <= mul[i] <= 2.0

*/

#include <cmath>
#include <limits>
#include <queue>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 46.94% */
/* Space Beats: 22.45% */

/* Time  Complexity: O(2^N * M * 2^N * N) */
/* Space Complexity: O(2^N * M)           */
class Solution {
public:
    double minTime(int n, int k, int m, vector<int>& time, vector<double>& mul)
    {
        const int V = 2 * (1 << n) * m;
        const int FULL_MASK = (1 << n) - 1;
        const double INF = numeric_limits<double>::infinity();

        /* Dijkstra's Algorithm */
        priority_queue<tuple<double, int, int, int>, vector<tuple<double, int, int, int>>, greater<>> min_heap;

        // {time, position, mask, multiplier_index}
        min_heap.push({0.0, 0, 0, 0});

        vector<vector<vector<double>>> min_distance(
            2, vector<vector<double>>(1 << n, vector<double>(m, INF))
        );

        min_distance[0][0][0] = 0.0;

        while ( ! min_heap.empty())
        {
            auto [curr_time, curr_position, curr_mask, curr_j] = min_heap.top();
            min_heap.pop();

            // Already VISITED with a SHORTER time
            if (curr_time > min_distance[curr_position][curr_mask][curr_j])
                continue;

            if (curr_mask == FULL_MASK && curr_position == 1)
                return round(curr_time * 1e5) / 1e5;

            if (curr_position == 0)
            {
                const int available_mask = FULL_MASK ^ curr_mask;

                // Enumerate every non-empty subset of people still at the starting side
                for (int group_mask = available_mask;
                     group_mask;
                     group_mask = (group_mask - 1) & available_mask)
                {
                    if (__builtin_popcount(group_mask) > k)
                        continue;

                    int max_time = 0;

                    for (int i = 0; i < n; i++)
                    {
                        if ((group_mask >> i) & 1)
                            max_time = max(max_time, time[i]);
                    }

                    const double cross_time = max_time * mul[curr_j];
                    const int new_j = (curr_j + (int)floor(cross_time)) % m;
                    const int new_mask = curr_mask | group_mask;

                    const double new_time = curr_time + cross_time;

                    if (new_time < min_distance[1][new_mask][new_j])
                    {
                        min_distance[1][new_mask][new_j] = new_time;
                        min_heap.push({new_time, 1, new_mask, new_j});
                    }
                }
            }
            else
            {
                // Exactly one person returns
                for (int i = 0; i < n; i++)
                {
                    if (!((curr_mask >> i) & 1))
                        continue;

                    const double return_time = time[i] * mul[curr_j];
                    const int new_j = (curr_j + (int)floor(return_time)) % m;
                    const int new_mask = curr_mask & ~(1 << i);

                    const double new_time = curr_time + return_time;

                    if (new_time < min_distance[0][new_mask][new_j])
                    {
                        min_distance[0][new_mask][new_j] = new_time;
                        min_heap.push({new_time, 0, new_mask, new_j});
                    }
                }
            }
        }

        return -1.0;
    }
};
