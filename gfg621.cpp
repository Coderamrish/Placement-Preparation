/*
Given an array arr[] of positive integers, construct a result array with the lexicographically largest possible permutation and the following conditions.
Result array is initially empty.
Process the elements of arr[] from left to right.
For each processed element of arr[], insert it either at the beginning or at the end of the result array.
Examples:
Input: arr[] = [3, 1, 2, 4]
Output: [4, 3, 1, 2]
Explanation: Insert 3 into the empty array. Append 1 and 2 at the end, then insert 4 at the beginning to obtain the lexicographically largest permutation.
Input: arr[] = [2, 5, 1, 7, 3]
Output: [7, 5, 2, 1, 3]
Explanation: Insert 2 at the beginning, followed by 5 and 7 at the beginning. Append 1 and 3 at the end to obtain the lexicographically largest permutation.
Input: arr[] = [1, 2, 3, 4]
Output: [4, 3, 2, 1]
Explanation: Insert each element at the beginning to obtain the lexicographically largest permutation.
Constraints:
1 ≤ arr.size() ≤ 105
1 ≤ arr[i] ≤ 109
*/
#include <bits/stdc++.h>
using namespace std;
vector<int> largestPermutation(vector<int> &arr)
{
    int n = arr.size();
    deque<int> dq;
    dq.push_back(arr[0]);
    for (int i = 1; i < n; i++)
    {
        if (arr[i] >= dq.front())
        {
            dq.push_front(arr[i]);
        }
        else
        {
            dq.push_back(arr[i]);
        }
    }
    vector<int> res(dq.begin(), dq.end());
    return res;
}
int main()
{
    vector<int> arr = {3, 1, 2, 4};
    vector<int> res = largestPermutation(arr);
    for (int num : res)
    {
        cout << num << " ";
    }
    cout << endl;
    return 0;
}