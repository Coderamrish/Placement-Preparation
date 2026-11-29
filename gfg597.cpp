/*
Given an undirected graph represented by an adjacency list adj[][] and two vertices u and v, find the minimum number of edges in a path from vertex u to vertex v. If no path exists between the two vertices, return -1.
Examples:
Input: adj[][] = [[1], [0, 2], [1, 3], [2, 4, 5], [3, 5], [4, 3]], u = 2, v = 5
Output: 2
Explanation: The path between vertex 2 and vertex 5: 2 -> 3 -> 5, has 2 edges.
Input: adj[][] = [[2, 3], [2], [1, 0], [0], [5], [4]], u = 1, v = 5
Output: -1
Explanation: There is no path between the two vertices.
Constraints:
1 ≤ adj.size() ≤ 105
0 ≤ adj[i][j], u, v < adj.size()
*/
#include <iostream>
#include <vector>
#include <queue>
using namespace std;
int bfs(int src, int dest, vector<vector<int>>& adj, 
        vector<bool>& visited) {
    queue<pair<int, int>> q;
    q.push({src, 0});
    while (!q.empty()) {
        auto [curr, edges] = q.front();
        q.pop();
        if (visited[curr]) continue;
        if (curr == dest) return edges;
        visited[curr] = true;
        for (int next : adj[curr]) {
            q.push({next, edges + 1});
        }
    }
    return -1;
}
int minEdges(vector<vector<int>>& adj, int u, int v) {
    int V = adj.size();
    vector<bool> visited(V, false);
    int minEdgesCount = bfs(u, v, adj, visited);
    return minEdgesCount == (int)1e9 ? -1 : minEdgesCount;
}
void addEdge(vector<vector<int>>& adj, int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}
int main() {
    int V = 6;
    vector<vector<int>> adj(V);
    addEdge(adj, 0, 1);
    addEdge(adj, 1, 2);
    addEdge(adj, 2, 3);
    addEdge(adj, 3, 4);
    addEdge(adj, 4, 5);
    addEdge(adj, 3, 5);
    int u = 2, v = 5;
    int minEdgesCount = minEdges(adj, u, v);
    cout << minEdgesCount << endl;
    return 0;
}