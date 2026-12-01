/*
    ============
    === HARD ===
    ============

    ================================
    4128) Weighted Range Sum Queries
    ================================

    ============
    Description:
    ============

    You are given an integer array nums of length n and a 2D integer array
    queries.

    Process the queries in order:

        + [1, idxi, vali]: Set nums[idxi] to vali.

        + [2, li, ri]: Calculate the weighted sum of the subarray from li to ri
          (inclusive): nums[li] + 2 * nums[li + 1] + ... + (ri - li + 1) *
          nums[ri].

    Return an integer array containing the results of all type 2 queries in
    order.

    ==============================================================================================
    FUNCTION: vector<long long> rangeWeightedSum(vector<int>& nums, vector<vector<int>>& queries);
    ==============================================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: nums = [1,2,3,4,5], queries = [[2,0,2],[1,2,6],[2,1,3],[2,3,4]]
    Output: [14,26,14]
    Explanation:
    i    queries[i]    Action    nums    Result
    0    [2, 0, 2]    1*1 + 2*2 + 3*3 = 14    [1, 2, 3, 4, 5]    14
    1    [1, 2, 6]    Update nums[2] = 6    [1, 2, 6, 4, 5]    -
    2    [2, 1, 3]    1*2 + 2*6 + 3*4 = 26    [1, 2, 6, 4, 5]    26
    3    [2, 3, 4]    1*4 + 2*5 = 14    [1, 2, 6, 4, 5]    14
    Thus, answer = [14, 26, 14].


    --- Example 2 ---
    Input: nums = [10,20], queries = [[1,0,5],[1,1,15]]
    Output: []
    Explanation:
    i    queries[i]    Action    nums    Result
    0    [1, 0, 5]    Update nums[0] = 5    [5, 20]    -
    1    [1, 1, 15]    Update nums[1] = 15    [5, 15]    -
    Thus, answer = [].


    --- Example 3 ---
    Input: nums = [2,3,3,6], queries = [[2,0,3],[2,3,3],[1,3,4],[2,0,3],[2,1,3]]
    Output: [41,6,33,21]
    Explanation:
    i    queries[i]    Action    nums    Result
    0    [2, 0, 3]    1*2 + 2*3 + 3*3 + 4*6 = 41    [2, 3, 3, 6]    41
    1    [2, 3, 3]    1*6 = 6    [2, 3, 3, 6]    6
    2    [1, 3, 4]    Update nums[3] = 4    [2, 3, 3, 4]    -
    3    [2, 0, 3]    1*2 + 2*3 + 3*3 + 4*4 = 33    [2, 3, 3, 4]    33
    4    [2, 1, 3]    1*3 + 2*3 + 3*4 = 21    [2, 3, 3, 4]    21
    Thus, answer = [41, 6, 33, 21].


    *** Constraints ***


*/

#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    The crux of this Solution is to realize how you can rewrite the "weighted
    sum" formula.

    The initial formula is:

         R                                    R
        ----                                 ----                                                                           
        \                                    \
         \                                    \
          \                                    \
           |  (i - L + 1) * nums[i]   <==>      |   (i - (L - 1)) * numis[i]
          /                                    /                                                                            
         /                                    /                                                                             
        /___                                 /___                                                                           
        i = L                                i = L                                                                          



    Now we can separate this even further:

         R                         R
        ----                      ----                                                                           
        \                         \
         \                         \
          \                         \
           |  (i * nums[i])   -      |  ((L-1) * nums[i])
          /                         /                                                                            
         /                         /                                                                             
        /___                      /___                                                                           
        i = L                     i = L                                                                          



    But here we can see that (L-1) is the common multiple among all in the
    2nd range sum, therefore since the sum is NOT depended on the L, we can
    take it out form the array index.

    Therefore, now we have:



         R                                 R
        ----                              ----                                                                           
        \                                 \
         \                                 \
          \                                 \
           |  (i * nums[i])   -   (L-1) *    |   nums[i]
          /                                 /                                                                            
         /                                 /                                                                             
        /___                              /___                                                                           
        i = L                             i = L                                                                          



    Now simply have two standard SegmentTrees:

        1) WeightedSegmentTree with: i * nums[i]
        2) StandardSEgmentTree with: nums[i]


    And do the most basic "range sum queries" and "point updates".

*/

/* Time  Beats: 18.16% */
/* Space Beats: 99.33% */

/* Time  Complexity: O(N * logN  +  Q * logN) */
/* Space Complexity: O(N)                     */
class SegmentTree {
private:
    static constexpr int MAX_N = 1e5;

    long long seg_tree[4 * MAX_N];
    int N;

public:
    SegmentTree(int n)
        : N(n)
    {

    }

    void construct(int idx, int start, int end, vector<int>& nums)
    {
        if (start == end)
        {
            seg_tree[idx] = 1LL * nums[start];
            return;
        }

        int mid = start + (end - start) / 2; // Low leaning mid

        construct(2*idx + 1, start, mid, nums);
        construct(2*idx + 2, mid+1, end, nums);

        seg_tree[idx] = seg_tree[2*idx + 1] +
                        seg_tree[2*idx + 2];
    }


    long long rsq(int q_left, int q_right)
    {
        return rsq(0, 0, N-1, q_left, q_right);
    }

    long long rsq(int idx, int start, int end, int q_left, int q_right)
    {
        if (q_left <= start && end <= q_right) // Total Overlap
            return seg_tree[idx];

        if (q_right < start || end < q_left) // No Overlap
            return 0; // Neutral element for SUM (i.e. addition)


        // Partial Overlap
        int mid = start + (end - start) / 2; // Low leaning mid

        return rsq(2*idx + 1, start, mid, q_left, q_right) + 
               rsq(2*idx + 2, mid+1, end, q_left, q_right);
    }



    void update(int pos, int new_val)
    {
        point_update(0, 0, N-1, pos, new_val);
    }

    void point_update(int idx, int start, int end, int pos, int new_val)
    {
        if (start == end)
        {
            seg_tree[idx] = 1LL * new_val;
            return;
        }

        int mid = start + (end - start) / 2; // Low leaning mid

        if (pos <= mid)
            point_update(2*idx + 1, start, mid, pos, new_val);
        else
            point_update(2*idx + 2, mid+1, end, pos, new_val);

        seg_tree[idx] = seg_tree[2*idx + 1] + 
                        seg_tree[2*idx + 2];
    }
};

class WeightedSegmentTree {
private:
    static constexpr int MAX_N = 1e5;

    long long weighted_seg_tree[4 * MAX_N];
    int N;

public:
    WeightedSegmentTree(int n)
        : N(n)
    {

    }

    void construct(int idx, int start, int end, vector<int>& nums)
    {
        if (start == end)
        {
            weighted_seg_tree[idx] = 1LL * start * nums[start];
            return;
        }

        int mid = start + (end - start) / 2; // Low leaning mid

        construct(2*idx + 1, start, mid, nums);
        construct(2*idx + 2, mid+1, end, nums);

        weighted_seg_tree[idx] = weighted_seg_tree[2*idx + 1] +
                                 weighted_seg_tree[2*idx + 2];
    }


    long long rsq(int q_left, int q_right)
    {
        return rsq(0, 0, N-1, q_left, q_right);
    }

    long long rsq(int idx, int start, int end, int q_left, int q_right)
    {
        if (q_left <= start && end <= q_right) // Total Overlap
            return weighted_seg_tree[idx];

        if (q_right < start || end < q_left) // No Overlap
            return 0; // Neutral element for SUM (i.e. addition)


        // Partial Overlap
        int mid = start + (end - start) / 2; // Low leaning mid

        return rsq(2*idx + 1, start, mid, q_left, q_right) + 
               rsq(2*idx + 2, mid+1, end, q_left, q_right);
    }


    void update(int pos, int new_val)
    {
        point_update(0, 0, N-1, pos, new_val);
    }

    void point_update(int idx, int start, int end, int pos, int new_val)
    {
        if (start == end)
        {
            weighted_seg_tree[idx] = 1LL * start * new_val;
            return;
        }

        int mid = start + (end - start) / 2; // Low leaning mid

        if (pos <= mid)
            point_update(2*idx + 1, start, mid, pos, new_val);
        else
            point_update(2*idx + 2, mid+1, end, pos, new_val);

        weighted_seg_tree[idx] = weighted_seg_tree[2*idx + 1] + 
                                 weighted_seg_tree[2*idx + 2];
    }
};

class Solution_Segment_Tree {
public:
    vector<long long> rangeWeightedSum(vector<int>& nums, vector<vector<int>>& queries)
    {
        const int N = nums.size();
        const int Q = queries.size();

        vector<long long> answer;
        answer.reserve(Q); // To prevenet repeated reallocations

        SegmentTree         standard_seg_tree(N);
        WeightedSegmentTree weighted_seg_tree(N);

        /* Construct both SEgment Trees */
        standard_seg_tree.construct(0, 0, N-1, nums);
        weighted_seg_tree.construct(0, 0, N-1, nums);


        for (const vector<int>& query : queries)
        {
            if (query[0] == 1)
            {
                const int& idx = query[1];
                const int& val = query[2];

                standard_seg_tree.update(idx, val);
                weighted_seg_tree.update(idx, val);
            }
            else // query[0] == 2
            {
                const int& l = query[1];
                const int& r = query[2];

                long long sum =           weighted_seg_tree.rsq(l, r) -
                                (l - 1) * standard_seg_tree.rsq(l, r);

                answer.push_back(sum);
            }
        }

        return answer;
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    Exacltly the same as above, however the only "catch" here is that this
    implementation of Fenwick Tree is a 1-based, therefore, each queries index
    needs to have +1 added.

*/

/* Time  Beats: 99.89% */
/* Space Beats: 95.63% */

/* Time  Complexity: O(N * loqN  +  Q * logN) */
/* Space Complexity: O(N)                     */
class Sum_Fenwick {
private:
    vector<long long> fenwick_sum;
    int n;

public:
    Sum_Fenwick(int n)
        : n(n), fenwick_sum(n + 1, 0)
    {}

    void construct(vector<int>& nums)
    {
        const int N = nums.size();

        for (int i = 1; i <= n; i++)
        {
            fenwick_sum[i] += nums[i-1];

            int idx = i + (i & -i); // A part of

            if (idx <= n)
                fenwick_sum[idx] += fenwick_sum[i];
        }
    }

    long long sum(int L, int R)
    {
        return prefix_sum(R) - prefix_sum(L - 1);
    }

    long long prefix_sum(int i)
    {
        long long sum = 0LL;

        while (i > 0)
        {
            sum += fenwick_sum[i];

            // Clear Last SET bit
            i -= i & -i;
        }

        return sum;
    }

    void update(int i, long long delta)
    {
        while (i <= n)
        {
            fenwick_sum[i] += delta;

            // Add Last SET bit
            i += i & -i;
        }
    }
};


class Weighted_Fenwick { // 1-based
private:
    vector<long long> fenwick_sum;
    int n;

public:
    Weighted_Fenwick(int n)
        : n(n), fenwick_sum(n + 1, 0)
    {}

    void construct(vector<int>& nums)
    {
        const int N = nums.size();

        for (int i = 1; i <= n; i++)
        {
            fenwick_sum[i] += 1LL * i * nums[i-1];

            int idx = i + (i & -i); // A part of

            if (idx <= n)
                fenwick_sum[idx] += fenwick_sum[i];
        }
    }

    long long sum(int L, int R)
    {
        return prefix_sum(R) - prefix_sum(L - 1);
    }

    long long prefix_sum(int i)
    {
        long long sum = 0LL;

        while (i > 0)
        {
            sum += fenwick_sum[i];

            // Clear Last SET bit
            i -= i & -i;
        }

        return sum;
    }

    void update(int i, long long delta)
    {
        while (i <= n)
        {
            fenwick_sum[i] += delta;

            // Add Last SET bit
            i += i & -i;
        }
    }
};

class Solution_Fenwick_Tree {
public:
    vector<long long> rangeWeightedSum(vector<int>& nums, vector<vector<int>>& queries)
    {
        const int N = nums.size();
        const int Q = queries.size();

        vector<long long> answer;
        answer.reserve(Q); // To prevenet repeated reallocations

        Sum_Fenwick      standard_fenwick(N);
        Weighted_Fenwick weighted_fenwick(N);

        standard_fenwick.construct(nums);
        weighted_fenwick.construct(nums);

        for (const vector<int>& query : queries)
        {
            if (query[0] == 1)
            {
                const int& idx = query[1];
                const int& val = query[2];

                long long delta = val - nums[idx];

                standard_fenwick.update(idx+1, delta);
                weighted_fenwick.update(idx+1, (idx+1) * delta);

                nums[idx] = val;
            }
            else // query[0] == 2
            {
                const int& l = query[1];
                const int& r = query[2];

                long long sum =           weighted_fenwick.sum(l+1, r+1) -
                                1LL * l * standard_fenwick.sum(l+1, r+1);

                answer.push_back(sum);
            }
        }

        return answer;
    }
};
