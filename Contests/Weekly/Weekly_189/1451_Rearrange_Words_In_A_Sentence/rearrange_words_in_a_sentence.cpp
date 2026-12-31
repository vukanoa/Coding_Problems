/*
    ==============
    === MEDIUM ===
    ==============

    ===================================
    1451) Rearrange Words in a Sentence
    ===================================

    ============
    Description:
    ============

    Given a sentence text (A sentence is a string of space-separated words) in
    the following format:

        + First letter is in upper case.
        + Each word in text are separated by a single space.

    Your task is to rearrange the words in text such that all words are
    rearranged in an increasing order of their lengths. If two words have the
    same length, arrange them in their original order.

    Return the new text following the format shown above.

    ===========================================
    FUNCTION: string arrangeWords(string text);
    ===========================================

    ==========================================================================
    ================================ EXAMPLES ================================
    ==========================================================================

    --- Example 1 ---
    Input: text = "Leetcode is cool"
    Output: "Is cool leetcode"
    Explanation: There are 3 words, "Leetcode" of length 8, "is" of length 2
    and "cool" of length 4. Output is ordered by length and the new first word
    starts with capital letter.

    --- Example 2 ---
    Input: text = "Keep calm and code on"
    Output: "On and keep calm code"
    Explanation: Output is ordered as follows:
    "On" 2 letters.
    "and" 3 letters.
    "keep" 4 letters in case of tie order by position in original text.
    "calm" 4 letters.
    "code" 4 letters.

    --- Example 3 ---
    Input: text = "To be or not to be"
    Output: "To be or to be not"


    *** Constraints ***
    text begins with a capital letter and then contains lowercase letters and
    single space between words.

    1 <= text.length <= 10^5

*/

#include <queue>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

/*
    ------------
    --- IDEA ---
    ------------

    TODO

*/

/* Time  Beats: 23.35% */
/* Space Beats: 13.77% */

/* Time  Complexity: O(N * logN) */
/* Space Complexity: O(N)        */
class Solution {
public:
    string arrangeWords(string text)
    {
        const int N = text.size();
        string result;
        result.reserve(N); // To prevent repeated reallocations

        istringstream iss(text);
        string word;

        priority_queue<tuple<int, int, string>, vector<tuple<int, int, string>>, greater<>> min_heap;

        int i = 0;
        while (getline(iss, word, ' '))
        {
            if (i == 0)
                word[0] = word[0] - 'A' + 'a';
            
            min_heap.push( {(int)word.size(), i, word} );
            ++i;
        }

        while ( ! min_heap.empty())
        {
            auto[len, order, str] = min_heap.top();
            min_heap.pop();

            result += str;
            result += ' ';
        }
        result.pop_back(); // Trailing space character
        result[0] = result[0] - 'a' + 'A';

        return result;
    }
};
