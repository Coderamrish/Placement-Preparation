/*
Given an integer n representing the number of points numbered from 0 to n - 1 and a 2D array intervals[][], where each intervals[i] = [l, r, count] represents an operation that adds count to every point in the range [l, r] (inclusive).
Initially, the count at each point is 0. Return an array of size n containing the total count at each point after applying all the given operations.
Examples:
Input: n = 5, intervals[][] = [[0, 1, 9], [1, 3, 5], [2, 4, 7]]
Output: [9, 14, 12, 12, 7]
Explanation: Initially, all points have a count of 0.
Interval [0, 1, 9] updates the counts to [9, 9, 0, 0, 0].
Interval [1, 3, 5] updates the counts to [9, 14, 5, 5, 0].
Interval [2, 4, 7] updates the counts to [9, 14, 12, 12, 7].
Input: n = 4, intervals[][] = [[0, 2, 2], [1, 3, 3]]
Output: [2, 5, 5, 3]
Explanation: Initially, all points have a count of 0. 
Interval [0, 2, 2] updates the counts to [2, 2, 2, 0]. 
Interval [1, 3, 3] updates the counts to [2, 5, 5, 3].
Constraints:
1 ≤ n, intervals.size() ≤ 105
intervals[i].size() = 3
0 ≤ l ≤ r ≤ n-1
1 ≤ count ≤ 104
*/
#include <iostream>
#include <vector>
using namespace std;
vector<int> pointCounts(int n, vector<vector<int>> &intervals)
{
    vector<int> ans(n, 0);
    for (auto &interval : intervals)
    {
        int l = interval[0];
        int r = interval[1];
        int count = interval[2];
        ans[l] += count;
        if (r + 1 < n)
            ans[r + 1] -= count;
    }
    for (int i = 1; i < n; i++)
    {
        ans[i] += ans[i - 1];
    }
    return ans;
}
int main()
{
    int n = 5;
    vector<vector<int>> intervals = {{0, 1, 9}, {1, 3, 5}, {2, 4, 7}};
    vector<int> result = pointCounts(n, intervals);
    cout << "[";
    for (int i = 0; i < n; i++)
    {
        cout << result[i];
        if (i < n - 1)
            cout << ", ";
    }
    cout << "]";
    return 0;
}