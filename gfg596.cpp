/*
Given an undirected graph with V vertices numbered from 0 to V - 1, represented by an adjacency list adj[][], where adj[i] contains all vertices adjacent to vertex i. Also given two vertices u and v, check whether a path exists between them.
Return true if a path exists, otherwise return false.
Examples:
Input: adj[][] = [[2, 3], [2], [0, 1], [0], [5], [4]], u = 1, v = 5
420046859
Output: false
Explanation: There is no path from vertex 1 to vertex 5.
Input: adj[][] = [[2, 3], [2], [0, 1], [0], [5], [4]], u = 2, v = 3
420046859
Output: true
Explanation: We can reach vertex 3 from vertex 2 via vertex 0.
1
Constraints:
2 ≤ adj.size() ≤ 105
0 ≤ adj[i][j], u, v < adj.size()
u != v
*/
#include <iostream>
#include <vector>
using namespace std;
vector<int> parent;
int findParent(int u)
{
    if (u == parent[u])
        return u;
    return parent[u] = findParent(parent[u]);
}
void unite(int u, int v)
{
    int pu = findParent(u);
    int pv = findParent(v);
    if (pu == pv)
        return;
    parent[pu] = pv;
}
bool dsu(vector<vector<int>> &adj, int u, int v)
{
    int V = adj.size();
    parent.resize(V);
    for (int i = 0; i < V; i++)
        parent[i] = i;
    for (int i = 0; i < V; i++)
    {
        for (int neighbor : adj[i])
        {
            unite(i, neighbor);
        }
    }
    return findParent(u) == findParent(v);
}
bool checkPath(vector<vector<int>> &adj, int u, int v)
{
    return dsu(adj, u, v);
}
int main()
{
    vector<vector<int>> adj = {{2, 3}, {2}, {0, 1}, {0}, {5}, {4}};
    int u = 2, v = 3;
    bool pathExists = checkPath(adj, u, v);
    cout << (pathExists ? "true" : "false") << endl;
    return 0;
}