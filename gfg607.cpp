/*
Given an undirected and weighted graph represented by an adjacency list adj[][][], where adj[u] contains pairs [v, w] representing an edge between vertices u and v with weight w.
Find the minimum weight cycle in the graph and return its total weight.
Note: The graph is guaranteed to contain at least one cycle.
Examples:
Input: adj[][][] = [[[1, 2], [4, 3]], [[0, 2], [2, 2], [3, 1], [4, 1]], [[1, 2], [3, 4]], [[1, 1], [2, 4]], [[1, 1], [0, 3]]]
Output: 6
Explanation: 
Minimum-weighted cycle is  0 -> 1 -> 4 -> 0 with a total weight of 6(2 + 1 + 3).
Input: adj[][][] = [[[1, 3], [4, 1]], [[0, 3], [2, 2], [4, 2], [3, 1]], [[1, 2], [3, 3]], [[1, 1], [4, 2], [2, 3]], [[0, 1], [1, 2], [3, 2]]]
Output: 5
Explanation: 
Minimum-weighted cycle is  1 -> 3 -> 4 -> 1 with a total weight of 5(1 + 2 + 2).
Constraints:
3 ≤ adj.size() ≤ 100
0 ≤ adj[i][j][0] < adj.size()
0 ≤ adj[i][j][1] ≤ 103
adj[i][j].size() = 2
*/

#include <bits/stdc++.h>
using namespace std;
int shortestPath(int V, vector<vector<vector<int>>>& adj,
                 int src, int dest) {
    vector<int> dist(V, INT_MAX);
    dist[src] = 0;
    priority_queue<pair<int, int>,
                   vector<pair<int, int>>,
                   greater<>> pq;
    pq.push({0, src});
    while (!pq.empty()) {
        pair<int, int> top = pq.top();
        pq.pop();
        int d = top.first;
        int u = top.second;
        if (d > dist[u])
            continue;
        for (auto& neighbor : adj[u]) {
            int v = neighbor[0];
            int w = neighbor[1];
            if ((u == src && v == dest) ||
                (u == dest && v == src))
                continue;
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist[dest];
}
int findMinCycle(vector<vector<vector<int>>>& adj) {
    int V = adj.size();
    int minCycle = INT_MAX;
    for (int u = 0; u < V; u++) {
        for (auto& edge : adj[u]) {
            int v = edge[0];
            int w = edge[1];
            if (u < v) {
                int dist = shortestPath(V, adj, u, v);
                if (dist != INT_MAX)
                    minCycle = min(minCycle, dist + w);
            }
        }
    }
    return minCycle;
}
int main() {
    vector<vector<vector<int>>> adj(5);
    adj[0] = {{1, 2}, {4, 3}};
    adj[1] = {{0, 2}, {2, 2}, {3, 1}, {4, 1}};
    adj[2] = {{1, 2}, {3, 4}};
    adj[3] = {{1, 1}, {2, 4}};
    adj[4] = {{1, 1}, {0, 3}};
    cout << findMinCycle(adj) << endl;
    return 0;
}