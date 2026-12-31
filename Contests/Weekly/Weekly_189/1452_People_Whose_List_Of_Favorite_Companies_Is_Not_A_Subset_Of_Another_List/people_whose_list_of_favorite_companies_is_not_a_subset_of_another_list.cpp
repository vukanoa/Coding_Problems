/*
    ==============
    === MEDIUM ===
    ==============

    =============================================================================
    1452) People Whose List of Favorite Companies is Not a Subset of Another List
    =============================================================================

    ============
    Description:
    ============

    Given the array favoriteCompanies where favoriteCompanies[i] is the list of
    favorites companies for the ith person (indexed from 0).

    Return the indices of people whose list of favorite companies is not a
    subset of any other list of favorites companies. You must return the
    indices in increasing order.

    ===============================================================================
    FUNCTION: vector<int> peopleIndexes(vector<vector<string>>& favoriteCompanies);
    ===============================================================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: favoriteCompanies = [["leetcode","google","facebook"],["google","microsoft"],["google","facebook"],["google"],["amazon"]]
    Output: [0,1,4] 
    Explanation: 
    Person with index=2 has favoriteCompanies[2]=["google","facebook"] which is a subset of favoriteCompanies[0]=["leetcode","google","facebook"] corresponding to the person with index 0. 
    Person with index=3 has favoriteCompanies[3]=["google"] which is a subset of favoriteCompanies[0]=["leetcode","google","facebook"] and favoriteCompanies[1]=["google","microsoft"]. 
    Other lists of favorite companies are not a subset of another list, therefore, the answer is [0,1,4].

    --- Example 2 ---
    Input: favoriteCompanies = [["leetcode","google","facebook"],["leetcode","amazon"],["facebook","google"]]
    Output: [0,1] 
    Explanation: In this case favoriteCompanies[2]=["facebook","google"] is a subset of favoriteCompanies[0]=["leetcode","google","facebook"], therefore, the answer is [0,1].

    --- Example 3 ---
    Input: favoriteCompanies = [["leetcode"],["google"],["facebook"],["amazon"]]
    Output: [0,1,2,3]


    *** Constraints ***
    1 <= favoriteCompanies.length <= 100
    1 <= favoriteCompanies[i].length <= 500
    1 <= favoriteCompanies[i][j].length <= 20
    All strings in favoriteCompanies[i] are distinct.
    All lists of favorite companies are distinct, that is, If we sort alphabetically each list then favoriteCompanies[i] != favoriteCompanies[j].
    All strings consist of lowercase English letters only.

*/

#include <algorithm>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 13.83% */
/* Space Beats: 45.74% */

/* Time  Complexity: O(N * M * max_len_company_name) */
/* Space Complexity: O(N * M * max_len_company_name) */
class Solution {
public:
    vector<int> peopleIndexes(vector<vector<string>>& favoriteCompanies)
    {
        const int N = favoriteCompanies.size();
        vector<int> result;
        result.reserve(N); // To prevent repeated reallocations

        vector<unordered_set<int>> present(N, unordered_set<int>());

        int idx = 0;
        unordered_map<string,int> name_to_idx;
        for (int i = 0; i < N; i++)
        {
            const vector<string>& companies = favoriteCompanies[i];
            
            for (const string& company : companies)
            {
                if (name_to_idx.find(company) == name_to_idx.end())
                    name_to_idx[company] = idx++;

                present[i].insert(name_to_idx[company]);
            }
        }

        for (int i = 0; i < N; i++)
        {
            int non_subsets = 0;
            
            for (int j = 0; j < N; j++)
            {
                if (i == j)
                    continue;
                
                bool is_subset = true;
                for (const auto& company : favoriteCompanies[i])
                {
                    if (present[j].count(name_to_idx[company]) == 0)
                    {
                        is_subset = false;
                        break;
                    }
                }

                if (is_subset)
                    ++non_subsets;
            }

            if (non_subsets == 0)
                result.push_back(i);
        }

        return result;
    }
};




/*
    ------------
    --- IDEA ---
    ------------

    
    STD Library function:

        std::includes(A.begin(), A.end(), B.begin(), B.end())

    checks whether every element in sorted range B exists in sorted range A,
    meaning B is a subset of A; both ranges MUST be sorted using the same
    ordering.

    elements must already be sorted before calling std::includes()

*/

/* Time  Complexity: O(M * logM  +  N ^2) */
/* Space Complexity: O(N)                 */
class Solution_2 {
public:
    vector<int> peopleIndexes(vector<vector<string>>& favoriteCompanies)
    {
        const int N = favoriteCompanies.size();
        vector<int> result;

        for (auto& companies : favoriteCompanies)
            sort(begin(companies), end(companies));

        for (int i = 0; i < N; i++)
        {
            bool is_subset = false;

            for (int j = 0; j < N && !is_subset; j++)
            {
                if (i != j)
                    is_subset = includes(
                        begin(favoriteCompanies[j]), end(favoriteCompanies[j]),
                        begin(favoriteCompanies[i]), end(favoriteCompanies[i])
                    );
            }

            if ( ! is_subset)
                result.push_back(i);
        }

        return result;
    }
};
