/*
An Eulerian Path is a path in a graph that visits every edge exactly once. An Eulerian Circuit is an Eulerian Path that starts and ends at the same vertex.
Given an undirected graph represented by an adjacency list adj[][], where adj[i] contains all vertices connected to vertex i by an edge, determine whether the graph contains an Eulerian Path or an Eulerian Circuit.
Return 2 if the graph contains an Eulerian Circuit.
Return 1 if the graph contains an Eulerian Path but not an Eulerian Circuit.
Return 0 if the graph contains neither.
Examples
Input: adj[][] = [[1, 2], [0, 2], [0, 1]]
Output: 2
Explanation: Following is an eulerian circuit in the mentioned graph: 1 -> 2 -> 0 -> 1
Input: adj[][] = [[1, 2], [0], [0]]
Output: 1
Explanation: Following is an eulerian path in the mentioned graph: 1 -> 0 -> 2
Constraints:
1 ≤ adj.size() ≤ 105
0 ≤ adj[i][j] < adj.size()
*/

#include <bits/stdc++.h>
using namespace std;
void dfsUtil(int u, vector<bool> &vis, vector<vector<int>> &adj)
{
    vis[u] = true;
    for (auto v : adj[u])
    {
        if (!vis[v])
            dfsUtil(v, vis, adj);
    }
}
bool isConnected(vector<vector<int>> &adj)
{
    int V = adj.size();
    vector<bool> vis(V, false);
    int i;
    for (i = 0; i < V; i++)
    {
        if (adj[i].size() > 0)
            break;
    }
    if (i == V)
        return true;
    dfsUtil(i, vis, adj);
    for (i = 0; i < V; i++)
    {
        if (!vis[i] && adj[i].size() > 0)
            return false;
    }
    return true;
}
int isEulerCircuit(vector<vector<int>> &adj)
{
    int V = adj.size();
    if (!isConnected(adj))
        return 0;
    int odd = 0;
    for (int i = 0; i < V; i++)
    {
        if (adj[i].size() & 1)
            odd++;
    }
    if (odd > 2)
        return 0;
    return odd ? 1 : 2;
}
int main()
{
    vector<vector<int>> adj = {
        {1, 2},
        {0, 2},
        {0, 1}
    };
    cout << isEulerCircuit(adj);
    return 0;
}