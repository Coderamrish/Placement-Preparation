/*
Given an integer array arr[], divide its elements into minimum number of subsets such that no subset contains duplicate elements.
Examples:
Input: arr[] = [1, 2, 3, 4]
Output: 1
Explanation: All elements are distinct, so the entire array can be placed in a single subset: [1, 2, 3, 4].
Input: arr[] = [1, 2, 3, 3]
Output: 2
Explanation: Since the element 3 appears twice, at least two subsets are required. We can partition the array into two subsets [1, 2, 3] and [3] or [1, 3] and [2, 3] such that both subsets have distinct elements.
Constraints:
1 ≤ arr.size() ≤ 105
1 ≤ arr[i] ≤ 109
*/
#include<bits/stdc++.h>
using namespace std;
int minSubsets(vector<int>& arr) {
    int n = arr.size();
    unordered_map<int, int> freq;
    int maxCnt = 0;
    for(int x : arr) {
        freq[x]++;
        maxCnt = max(maxCnt, freq[x]);
    }
    return maxCnt;
}
int main() {
     vector<int> arr = {40, 50, 30, 40, 50, 30, 30};
    cout << minSubsets(arr);
    return 0;
}