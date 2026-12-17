/*
Given an undirected graph with V vertices numbered from 0 to V - 1 and an edge list edges[][], where each edge is represented as [u, v], indicating an edge between vertices u and v, check whether the graph is a tree.
Return true if the graph is a tree; otherwise, return false.
Note: The input graph can have self-loops and multiple edges.
Examples:
Input: V = 4, edges = [[0, 1], [0, 2], [1, 2], [2, 3]]
Output: false
Explanation: The graph contains a cycle, therefore it is not a tree.
Input: V = 4, edges = [[0, 1], [1, 2], [2, 3]]
Output: true
Explanation: Every node is connected and the graph has no cycles, so it is a tree.
Constraints:
1 ≤ V ≤ 105
0 ≤ edges.size() ≤ 105
0 ≤ edges[i][j] < V
edges[i].size() = 2
*/
#include <bits/stdc++.h>
using namespace std;
int findParent(int node, vector<int> &parent)
{
    if (parent[node] == node)
        return node;
    return parent[node] = findParent(parent[node], parent);
}
bool unionSets(int u, int v, vector<int> &parent, vector<int> &rank)
{
    int pu = findParent(u, parent);
    int pv = findParent(v, parent);
    if (pu == pv)
        return false;
    if (rank[pu] < rank[pv])
        parent[pu] = pv;
    else if (rank[pu] > rank[pv])
        parent[pv] = pu;
    else
    {
        parent[pv] = pu;
        rank[pu]++;
    }
    return true;
}
bool isTree(int V, vector<vector<int>> &edges)
{
    if (edges.size() != V - 1)
        return false;
    vector<int> parent(V);
    vector<int> rank(V, 0);
    for (int i = 0; i < V; i++)
        parent[i] = i;
    for (auto &edge : edges)
    {
        int u = edge[0];
        int v = edge[1];
        if (!unionSets(u, v, parent, rank))
            return false;
    }
    return true;
}
int main()
{
    int V = 4;
    vector<vector<int>> edges = {{0, 1}, {0, 2}, {1, 2}, {2, 3}};
    if (isTree(V, edges))
        cout << "true";
    else
        cout << "false";
    return 0;
}