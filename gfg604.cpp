/*
Given a Directed Acyclic Graph (DAG) with V vertices numbered from 0 to V - 1, represented as an adjacency list adj[][], where adj[u] contains all vertices directly reachable from vertex u.
Return a 2D array containing all ancestors of each vertex, sorted in ascending order.
A vertex u is considered an ancestor of vertex v if there exists a directed path from u to v in the graph.
Examples:
Input: adj[][] = [[4], [2], [], [], [1, 3]]
Output: [[], [0, 4], [0, 1, 4], [0, 4], [0]]
Explanation: 
There is no ancestor of 0.
Ancestors of 1 are 0, 4.
Ancestors of 2 are 0, 1, 4.
Ancestors of 3 are 0, 4.
Ancestors of 4 is 0.
Input: adj[][] = [[1, 2], [2], [3], []]
Output: [[], [0], [0, 1], [0, 1, 2]]
Explanation:
There is no ancestor of 0.
Ancestors of 1 is 0.
Ancestors of 2 are 0, 1.
Ancestors of 3 are 0, 1, 2.
Constraints:
1 ≤ adj.size() ≤ 103
0 ≤ adj[i][j] < adj.size()
*/

#include <algorithm>
#include <iostream>
#include <queue>
#include <unordered_set>
#include <vector>
using namespace std;
vector<vector<int>> findAncestors(vector<vector<int>> &adj)
{
    int n = adj.size();
    vector<unordered_set<int>> ancestors(n);
    vector<int> inDeg(n, 0);
    queue<int> q;
    for (int u = 0; u < n; u++)
    {
        for (int v : adj[u])
        {
            inDeg[v]++;
        }
    }
    for (int i = 0; i < n; i++)
    {
        if (inDeg[i] == 0)
            q.push(i);
    }
    int count = 0;
    while (!q.empty())
    {
        int cur = q.front();
        q.pop();
        count++;
        for (int desc : adj[cur])
        {
            for (int anc : ancestors[cur])
            {
                ancestors[desc].insert(anc);
            }
            ancestors[desc].insert(cur);
            if (--inDeg[desc] == 0)
                q.push(desc);
        }
    }
    if (count != n)
        return {};
    vector<vector<int>> result(n);
    for (int i = 0; i < n; i++)
    {
        result[i].assign(ancestors[i].begin(), ancestors[i].end());
        sort(result[i].begin(), result[i].end());
    }
    return result;
}
int main()
{
    vector<vector<int>> adj = {{4}, {2}, {}, {}, {1, 3}};
    vector<vector<int>> ancestors = findAncestors(adj);
    cout << "[";
    for (int i = 0; i < ancestors.size(); i++)
    {
        cout << "[";
        for (int j = 0; j < ancestors[i].size(); j++)
        {
            cout << ancestors[i][j];
            if (j + 1 < ancestors[i].size())
                cout << ", ";
        }
        cout << "]";
        if (i + 1 < ancestors.size())
            cout << ", ";
    }
    cout << "]\n";
    return 0;
}