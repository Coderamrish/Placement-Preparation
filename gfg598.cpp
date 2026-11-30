/*
Given a Directed Acyclic Graph (DAG) with V vertices numbered from 0 to V - 1, represented by an adjacency list adj[][], where adj[i] contains all vertices reachable from vertex i through a directed edge.

You are also given two vertices u and v, count the total number of distinct paths from vertex u to vertex v. If no path exists between vertex u and vertex v, return 0.

Note: Since the number of distinct paths can be very large, return modulo 109 + 7.

Examples:

Input: adj[][] = [[1, 2, 4], [3, 4], [4], [2], []], u = 0, v = 4
Output: 4
Explanation: 

There are 4 paths from 0 to 4.
0 -> 4
0 -> 1 -> 4
0 -> 2 -> 4
0 -> 1 -> 3 -> 2 -> 4.
Input: adj[][] = [[1, 3], [2, 3], [3], []], u = 0, v = 3
Output: 3
Explanation:

There are 3 paths from 0 to 3.
0 -> 3
0 -> 1 -> 3
0 -> 1 -> 2 -> 3.
Constraints:

2 ≤ adj.size() ≤ 5 * 104
0 ≤ adj[i][j], u, v < adj.size()
u != v
*/
#include <iostream>
#include <queue>
#include <vector>
using namespace std;
const int MOD = 1000000007;
int countPaths(vector<vector<int>> &adj, int u, int v)
{
    int V = adj.size();
    vector<int> indegree(V, 0);
    for (int i = 0; i < V; i++)
    {
        for (int node : adj[i])
        {
            indegree[node]++;
        }
    }
    queue<int> q;
    vector<int> topo;
    for (int i = 0; i < V; i++)
    {
        if (indegree[i] == 0)
            q.push(i);
    }
    while (!q.empty())
    {
        int node = q.front();
        q.pop();
        topo.push_back(node);s
        for (int next : adj[node])
        {
            if (--indegree[next] == 0)
                q.push(next);
        }
    }
    vector<int> dp(V, 0);
    dp[v] = 1;
    for (int i = topo.size() - 1; i >= 0; i--)
    {
        int node = topo[i];
        if (node == v)
            continue;
        for (int next : adj[node])
        {
            dp[node] = (dp[node] + dp[next]) % MOD;
        }
    }
    return dp[u];
}
int main()
{
    vector<vector<int>> adj = {{1, 2, 4}, {3, 4}, {4}, {2}, {}};
    int u = 0, v = 4;
    cout << countPaths(adj, u, v) << endl;
    return 0;
}