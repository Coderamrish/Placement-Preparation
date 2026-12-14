/*
Given an undirected acyclic graph with V vertices numbered from 0 to V - 1, represented by an adjacency list adj[][], and an integer x, find the level of vertex x.
The level of a vertex is the minimum number of edges required to reach it from vertex 0.
Return -1 if vertex x is not reachable from vertex 0.
Examples:
Input: adj[][] = [[1, 2], [0, 3], [0, 4], [1], [2]], x = 4
Output: 2
Explanation: The path from vertex 0 to vertex 4 is 0 -> 2 -> 4, which contains 2 edges. Therefore, the level of vertex 4 is 2.
Input: adj[][] = [[1, 2], [0, 3], [0, 5], [1], [6], [2], [4]], x = 4
Output: -1
Explanation: Vertex 4 is not connected to vertex 0. Therefore, vertex 4 cannot be reached from vertex 0, so the answer is -1.
Constraints:
1 ≤ adj.size() ≤ 105
0 ≤ adj[i][j], x < adj.size()
The graph does not contain multiple edges.
*/

#include <bits/stdc++.h>
using namespace std;
int nodeLevel(vector<vector<int>>& adj, int x) {
    int V = adj.size();
    if (x < 0 || x >= V) {
        return -1;
    }
    vector<bool> visited(V, false);
    vector<int> level(V, -1);
    queue<int> q;
    q.push(0);
    visited[0] = true;
    level[0] = 0;
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        if (curr == x) {
            return level[curr];
        }
        for (int neighbor : adj[curr]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                level[neighbor] = level[curr] + 1;
                q.push(neighbor);
            }
        }
    }
    return -1;
}
int main() {
    vector<vector<int>> adj = {
        {1, 2}, {0, 3, 4}, {0, 5}, {1}, {1}, {2}
    };
    int x = 4;
    cout << nodeLevel(adj, x) << "\n";
    return 0;
}