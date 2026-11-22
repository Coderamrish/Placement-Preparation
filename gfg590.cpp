/*
Given an array arr[] and a positive integer k, find the length of the longest subarray whose sum is divisible by k.
Note: If there is no subarray with sum divisible by k, then return 0.
Examples:
Input: arr[] = [2, 7, 6, 1, 4, 5], k = 3
Output: 4
Explanation: The subarray [7, 6, 1, 4] has sum = 18, which is divisible by 3.
Input: arr[] = [-2, 2, -5, 12, -11, -1, 7], k = 3
Output: 5
Explanation: The subarray [2, -5, 12, -11, -1] has sum = -3, which is divisible by 3.
Input: arr[] = [1, 2, -2], k = 2
Output: 2
Explanation: The subarray is [2, -2] has sum = 0, which is divisible by 2.
Constraints:
1 ≤ arr.size(), k ≤ 105
-105 ≤ arr[i] ≤ 105
*/
#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;
int longestSubarrayDivK(vector<int> &arr, int k) {
    int n = arr.size(), res = 0;
    unordered_map<int, int> prefIdx;
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum = ((sum + arr[i]) % k + k) % k;
        if (sum == 0)
            res = i + 1;
        else if (prefIdx.find(sum) != prefIdx.end()) {
            res = max(res, i - prefIdx[sum]);
        }
        else {
            prefIdx[sum] = i;
        }
    }
    return res;
}
int main() {
    vector<int> arr = {2, 7, 6, 1, 4, 5};
    int k = 3;
    cout << longestSubarrayDivK(arr, k);
}