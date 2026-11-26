/*
Given a string s and a 2D array queries[][], where each query consists of two integers l and r, find the number of vowels in the substring s[l....r] for each query. The substring includes both indices l and r.

Return an array containing the answers to all queries in the order they are given.

Examples:

Input: s = "geeksforgeeks", queries[][] = [[1, 3], [2, 4], [1, 9]]
Output: [2, 1, 4]
Explanation:
Query 1: "eek" has 2 vowels (e, e).
Query 2: "eks" has 1 vowel (e).
Query 3: "eeksforge" has 4 vowels (e, e, o, e).
Input: s = "helloworld", queries[][] = [[0, 4], [5, 9], [0, 9]]
Output: [2, 1, 3]
Explanation:
Query 1: "hello" has 2 vowels (e, o).
Query 2: "world" has 1 vowel (o).
Query 3: "helloworld" has 3 vowels (e, o, o).
Constraints:

1 ≤ s.size(), queries.size() ≤ 105
s consists only of lowercase English alphabets
queries[i].size() = 2
0 ≤ queries[i][0] ≤ queries[i][1] < s.size()
*/
#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<int> countVowels(string s, vector<vector<int>> &queries)
{
    int n = s.size();
    vector<int> prefix(n + 1, 0);
    vector<int> ans;
    for (int i = 0; i < n; i++)
    {
        char ch = s[i];
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u')
        {
            prefix[i + 1] = prefix[i] + 1;
        }
        else
        {
            prefix[i + 1] = prefix[i];
        }
    }
    for (auto &query : queries)
    {
        int l = query[0];
        int r = query[1];
        ans.push_back(prefix[r + 1] - prefix[l]);
    }
    return ans;
}
int main()
{
    string s = "geeksforgeeks";
    vector<vector<int>> queries = {{1, 3}, {2, 4}, {1, 9}};
    vector<int> ans = countVowels(s, queries);
    cout << "[";
    for (int i = 0; i < ans.size(); i++)
    {
        if (i > 0)
            cout << ", ";
        cout << ans[i];
    }
    cout << "]" << endl;
    return 0;
}