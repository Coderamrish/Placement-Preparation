/*
Given an integer array arr[] and two integers l and r, find the number of subarrays whose maximum element lies in the range [l, r] (inclusive).
Examples:
Input: arr[] = [1, 2, 3, 4, 5], l = 2, r = 5
Output: 14
Explanation: Valid subarrays are: [2], [3], [4], [5], [1, 2], [2, 3], [3, 4], [4, 5], [1, 2, 3], [2, 3, 4], [3, 4, 5], [1, 2, 3, 4], [2, 3, 4, 5], [1, 2, 3, 4, 5].
Input: arr[] = [3, 1, 6, 4], l = 3, r = 6
Output: 9
Explanation: Valid subarrays are: [3], [6], [4], [3, 1], [1, 6], [6, 4], [3, 1, 6], [1, 6, 4], [3, 1, 6, 4].
Input: arr[] = [1, 2, 3, 4], l = 5, r = 7
Output: 0
Explanation: There is no subarray where the maximum is at least 5 and at most 7.
Constraints:
1 ≤ arr.size() ≤ 5 * 104
1 ≤ arr[i] ≤ 108
1 ≤ l ≤ r
r ≤ 108
*/
#include<bits/stdc++.h>
using namespace std;

int countSubarrays(vector<int>& arr, int l, int r) {
    int n = arr.size();
    int cnt = 0;
    int left = -1, right = -1;
    for(int i = 0; i < n; i++) {
        if(arr[i] > r) {
            left = i;
            right = -1;
        }
        if(arr[i] >= l && arr[i] <= r) {
            right = i;
        }
        if(right != -1) {
            cnt += right - left;
        }
    } 
    return cnt;
}
int main() {
    int n;
    cin >> n;
    vector<int> arr(n);
    for(int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    int l, r;
    cin >> l >> r;
    cout << countSubarrays(arr, l, r);
    return 0;
}