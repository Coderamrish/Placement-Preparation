/*
Given an array arr[] of positive integers, find four indices a, b, c, and d such that arr[a] + arr[b] = arr[c] + arr[d], where a, b, c, d are all distinct indices.
If multiple such quadruplets exist, return the one that is lexicographically smallest when the indices are considered in the order a, b, c, d.
If no such quadruplet exists, return {-1, -1, -1, -1}. 
Ensure a < b and c < d, and the pair (a, b) is lexicographically smaller than the pair (c, d).
Examples:
Input: arr[] = [3, 4, 7, 1, 2, 9, 8]
Output: [0, 2, 3, 5]
Explanation: arr[0] + arr[2] = 3 + 7 = 10, arr[3] + arr[5] = 1 + 9 = 10. 
This is the lexicographically smallest such quadruplet of indices.
Input: arr[] = [1, 2, 3, 3]
Output: [-1, -1, -1, -1]
Explanation: No two distinct pairs of indices produce the same sum.
Constraints:
4 ≤ arr.size() ≤ 103
1 ≤ arr[i] ≤ 107
*/

#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;
vector<int> findPairs(vector<int> &arr)
{
    int n = arr.size();
    unordered_map<int, vector<pair<int, int>>> mp;

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
            mp[arr[i] + arr[j]].push_back({i, j});
    }
    for (auto &[sum, v] : mp)
        sort(v.begin(), v.end());
    for (int a = 0; a < n; a++)
    {
        for (int b = a + 1; b < n; b++)
        {
            int sum = arr[a] + arr[b];
            auto it = mp.find(sum);
            if (it == mp.end())
                continue;
            for (auto &[c, d] : it->second)
            {
                if (c == a || c == b || d == a || d == b)
                    continue;
                if (a < c || (a == c && b < d))
                    return {a, b, c, d};
            }
        }
    }
    return {-1, -1, -1, -1};
}
int main()
{
    vector<int> arr = {3, 4, 7, 1, 2, 9, 8};
    vector<int> res = findPairs(arr);
    cout << "[";
    for (int i = 0; i < 4; i++)
    {
        if (i > 0)
            cout << ", ";
        cout << res[i];
    }
    cout << "]" << endl;
}