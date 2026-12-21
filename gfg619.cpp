/*
Given an array presum[] representing the prefix sums of an original array, reconstruct and return the original array.
The prefix sum at index i represents the sum of all elements from index 0 to i in the original array.
Examples:
Input: presum[] = [5, 7, 10, 11, 18]
Output:  [5, 2, 3, 1, 7]
Explanation:  The given presum array [5, 7, 10, 11, 18] is sum of prefixes of  [5, 2, 3, 1, 7] 
Prefix sum array for the output array can be validated as {5, 5+2, 5+2+3, 5+2+3+1, 5+2+3+1+7} = {5, 7, 10, 11, 18}
Input: presum[] = [45, 57, 63, 78, 89, 97]
Output:  [45, 12, 6, 15, 11, 8]
Explanation: The given presum array [45, 57, 63, 78, 89, 97] is sum of prefixes of  [45, 12, 6, 15, 11, 8]. 
Prefix sum array for the output array can be validated as {45, 45+12, 45+12+6, 45+12+6+15, 45+12+6+15+11, 45+12+6+15+11+8} =  [45, 57, 63, 78, 89, 97]
Constraints:
1 ≤ presum.size() ≤ 105
-109 ≤ presum[i] ≤ 109
*/
#include<bits/stdc++.h>
using namespace std;
vector<int> reconstructOriginalArray(vector<int>& presum) {
    int n = presum.size();
    for(int i = n - 1; i > 0; i--) {
        presum[i] = presum[i] - presum[i - 1];
    }
    return presum;
}
int main() {
    int n;
    cin >> n;
    vector<int> presum(n);
    for(int i = 0; i < n; i++) {
        cin >> presum[i];
    }
    vector<int> ans = reconstructOriginalArray(presum);
    for(int i = 0; i < n; i++) {
        cout << ans[i] << " ";
    }
cout << endl;
    return 0;
}