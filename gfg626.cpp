/*
Given an integer array arr[], find the sum of the ranges of all possible non-empty subarrays.
The range of a subarray is defined as the difference between its maximum and minimum elements (i.e., maximum - minimum).
Note: The sum of all subarray ranges is guaranteed to fit in a 32-bit signed integer.
Examples:
Input: arr[] = [1, 2, 3]
Output: 4
Explanation: All possible non-empty subarrays and their corresponding ranges are:
[1] -> 1 - 1 = 0
[2] -> 2 - 2 = 0
[3] -> 3 - 3 = 0
[1, 2] -> 2 - 1 = 1
[2, 3] -> 3 - 2 = 1
[1, 2, 3] -> 3 - 1 = 2
Therefore, the sum of all subarray ranges is 0 + 0 + 0 + 1 + 1 + 2 = 4.
Input: arr[] = [-32, 0, -2, 72]
Output: 318
Explanation: All possible non-empty subarrays and their corresponding ranges are:
[-32] -> -32 - (-32) = 0
[0] -> 0 - 0 = 0
[-2] -> -2 - (-2) = 0
[72] -> 72 - 72 = 0
[-32, 0] -> 0 - (-32) = 32
[0, -2] -> 0 - (-2) = 2
[-2, 72] -> 72 - (-2) = 74
[-32, 0, -2] -> 0 - (-32) = 32
[0, -2, 72] -> 72 - (-2) = 74
[-32, 0, -2, 72] -> 72 - (-32) = 104
Therefore, the sum of all subarray ranges is 0 + 0 + 0 + 0 + 32 + 2 + 74 + 32 + 74 + 104 = 318.
Constraints:
1 ≤ arr.size() ≤ 105
-103 ≤ arr[i] ≤ 103
*/

#include <iostream>
#include <stack>
#include <vector>
using namespace std;
int subarrayRanges(vector<int> &arr)
{
    int n = arr.size();
    vector<int> leftMin(n), rightMin(n);
    vector<int> leftMax(n), rightMax(n);
    stack<int> st;
    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && arr[st.top()] > arr[i])
            st.pop();
        leftMin[i] = st.empty() ? i + 1 : i - st.top();
        st.push(i);
    }
    while (!st.empty())
        st.pop();
    for (int i = n - 1; i >= 0; i--)
    {
        while (!st.empty() && arr[st.top()] >= arr[i])
            st.pop();
        rightMin[i] = st.empty() ? n - i : st.top() - i;
        st.push(i);
    }
    while (!st.empty())
        st.pop();
    for (int i = 0; i < n; i++)
    {
        while (!st.empty() && arr[st.top()] < arr[i])
            st.pop();
        leftMax[i] = st.empty() ? i + 1 : i - st.top();
        st.push(i);
    }
    while (!st.empty())
        st.pop();
    for (int i = n - 1; i >= 0; i--)
    {
        while (!st.empty() && arr[st.top()] <= arr[i])
            st.pop();
        rightMax[i] = st.empty() ? n - i : st.top() - i;
        st.push(i);
    }
    int totalSum = 0;
    for (int i = 0; i < n; i++)
    {
        int maxContri = leftMax[i] * rightMax[i] * arr[i];
        int minContri = leftMin[i] * rightMin[i] * arr[i];
        totalSum += (maxContri - minContri);
    }
    return totalSum;
}
int main()
{
    vector<int> arr = {1, 2, 3};
    cout << subarrayRanges(arr) << endl;
    return 0;
}