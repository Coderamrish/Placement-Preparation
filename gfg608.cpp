/*
Given an undirected graph with V vertices numbered from 0 to V-1, represented by a 2D adjacency list adj[][], where adj[i] contains all vertices adjacent to vertex i.

Find the length of the shortest cycle in the graph. If the graph does not contain any cycle, return -1.


Note: A cycle is a path that starts and ends at the same vertex without repeating any edge or vertex (except the start/end vertex). The shortest cycle is the one with the minimum number of edges.

Examples:

Input: adj[][] = [[5, 6], [5, 6, 4], [6, 3], [2, 4], [3, 1], [0, 1], [0, 1, 2]]

Output: 4
Explanation: Possible cycles are: 
0 -> 5 -> 1 -> 6 -> 0 (length = 4)
1 -> 4 -> 3 -> 2 -> 6 -> 1 (length = 5)
The smallest one is 0 -> 5 -> 1 -> 6 -> 0, with length 4. 
Input: adj[][] = [[5, 6], [2, 4, 5, 6], [1, 6, 3], [2, 4], [1, 3], [0, 1], [0, 1, 2]]

Output: 3
Explanation: Possible cycles include:
1 -> 2 -> 6 -> 1 (length = 3)
1 -> 2 -> 3 -> 4 -> 1 (length = 4)
0 -> 5 -> 1 -> 6 -> 0 (length = 4)
The smallest one is 1 -> 2 -> 6 -> 1, with length 3.
Constraints:

1 ≤ adj.size() ≤ 103
0 ≤ adj[i][j] < adj.size()
The graph does not contain self-loops or parallel edges.
*/
#include <climits>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;
int shortCycle(vector<vector<int>> &adj)
{
    int V = adj.size();
    int ans = INT_MAX;
    vector<vector<int>> edges;
    for (int u = 0; u < V; u++)
    {
        for (int v : adj[u])
        {
            if (u < v)
                edges.push_back({u, v});
        }
    }
    for (auto &e : edges)
    {
        int u = e[0], v = e[1];
        vector<int> dist(V, -1);
        queue<int> q;
        dist[u] = 0;
        q.push(u);
        while (!q.empty())
        {
            int node = q.front();
            q.pop();
            for (int nei : adj[node])
            {
                if ((node == u && nei == v) || (node == v && nei == u))
                    continue;
                if (dist[nei] == -1)
                {
                    dist[nei] = dist[node] + 1;
                    q.push(nei);
                }
            }
        }
        if (dist[v] != -1)
            ans = min(ans, dist[v] + 1);
    }
    return (ans == INT_MAX) ? -1 : ans;
}
int main()
{
    vector<vector<int>> adj = {{5, 6}, {4, 5, 6}, {3, 6}, {2, 4}, {1, 3}, {0, 1}, {0, 1, 2}};
    int result = shortCycle(adj);
    cout << result << endl;
    return 0;
}