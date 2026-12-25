/*
Given an integer n and an array arr[] of size k, representing the first k terms of a sequence, find the term F(n). Each subsequent term is defined as the product of the previous k terms.
The sequence is defined as follows:
F(i) = arr[i], for 0 ≤ i < k.
F(i) = F(i - 1) × F(i - 2) × ... × F(i - k), for i ≥ k.
Here, F(i) represents the term at index i. Since the answer can be very large, return it modulo 109 + 7.
Note: The sequence follows zero-based indexing.
Examples:
Input: n = 5, arr[] = [1, 2]
Output: 32
Explanation: Each term is the product of the previous two terms. The sequence is [1, 2, 2, 4, 8, 32]. Therefore, F5 = 32.
Input: n = 5, arr[] = [1, 2, 3]
Output: 648
Explanation: Each term is the product of the previous three terms. The sequence is [1, 2, 3, 6, 36, 648]. Therefore, F5 = 648.
Input: n = 7, arr[] = [2, 3]
Output: 408146688
Explanation: The sequence is [2, 3, 6, 18, 108, 1944, 209952, 408146688]. Therefore, F7 = 408146688.
Constraints:
2 ≤ n, arr.size() ≤ 105
1 ≤ arr[i] ≤ 109
n ≥ arr.size()
*/
#include <deque>
#include <iostream>
#include <vector>
using namespace std;
int findNthTerm(int n, vector<int> &arr)
{
    const int MOD = 1e9 + 7;
    int k = arr.size();
    deque<long long> dq(arr.begin(), arr.end());
    int old = 0;
    long long pre = 1;
    for (int i = k; i <= n; i++)
    {
        if (old == 0)
        {
            for (int j = k - 2; j >= 0; j--)
            {
                dq[j] = (dq[j] * dq[j + 1]) % MOD;
            }
            old = k;
            pre = 1;
        }
        long long term = (dq.front() * pre) % MOD;
        dq.pop_front();
        old--;
        dq.push_back(term);
        pre = (pre * term) % MOD;
    }
    return dq.back();
}
int main()
{
    int n = 5;
    vector<int> arr = {1, 2, 3};
    cout << findNthTerm(n, arr);
    return 0;
}