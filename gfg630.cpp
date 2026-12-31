/*
Given an arr[] of integers, partition the array into the minimum number of subsequences such that every subsequence is strictly decreasing. Return the minimum number of subsequences required.
Note: A subsequence is formed by deleting zero or more elements from the array without changing the relative order of the remaining elements.
Examples:
Input: arr[] = [3, 5, 1, 2]
Output: 2
Explanation: We can split the array into two subsequences. [3, 1], [5, 2] Both are strictly decreasing subsequence.
Input: arr[] = [3, 3, 3]
Output: 3
Explanation: We need strictly decreasing subsequences so 3 subsequence is required i.e. [3], [3] and [3].
Constraints:
1 ≤ arr.size() ≤ 105
1 ≤ arr[i] ≤ 109
*/

#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
int minDecreasingSub(vector<int> &arr)
{
    vector<int> ends;
    for (int x : arr)
    {
        auto it = upper_bound(ends.begin(), ends.end(), x);
        if (it == ends.end())
            ends.push_back(x);
        else
            *it = x;
    }
    return ends.size();
}
int main()
{
    vector<int> arr = {3, 5, 1, 2};
    cout << minDecreasingSub(arr);
    return 0;
}