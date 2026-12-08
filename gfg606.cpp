/*
Given an undirected, weighted, and connected graph represented by an adjacency list adj[][][], where adj[u] contains pairs [v, w] representing an edge between vertices u and v with weight w.
A Minimum Spanning Tree (MST) is a subset of edges that connects all vertices of the graph without forming any cycle and has the minimum possible total edge weight.
Find the total weight of the Minimum Spanning Tree (MST) using Prim's Algorithm.
Examples:
Input: adj[][][] = [[[1, 5], [2, 1]], [[0, 5], [2, 3]], [[0, 1], [1, 3]]]
Output: 4
Explanation:
The MST contains edges (0, 2) with weight 1 and (1, 2) with weight 3. The total weight is 1 + 3 = 4.
Input: adj[][][] = [[[1, 5]], [[0, 5]]]
Output: 5 
Explanation: Only one Spanning Tree is possible which has a weight of 5.
Constraints:
2 ≤ adj.size() ≤ 103
0 ≤ adj[i][j][0] < adj.size()
1 ≤ adj[i][j][1] ≤ 103
adj[i][j].size() = 2
*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;
int primMST(vector<vector<vector<int>>> &adj) {
    int V = adj.size();
    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;
    vector<bool> visited(V, false);
    int res = 0;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto p = pq.top();
        pq.pop();
        int wt = p.first;
        int u = p.second;
        if (visited[u])
            continue;
        res += wt;
        visited[u] = true;
        for (auto &v : adj[u]) {
            if (!visited[v[0]]) {
                pq.push({v[1], v[0]});
            }
        }
    }
    return res;
}
int main() {
    int V = 3;
    vector<vector<vector<int>>> adj(V);
    adj[0].push_back({1, 5});
    adj[1].push_back({0, 5});
    adj[1].push_back({2, 3});
    adj[2].push_back({1, 3});
    adj[0].push_back({2, 1});
    adj[2].push_back({0, 1});
    cout << primMST(adj) << endl;
    return 0;
}