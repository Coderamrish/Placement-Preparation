/*
Given an undirected weighted graph with V vertices numbered from 1 to V, represented by an adjacency list adj[][][], where adj[u] contains pairs [v, w] representing an undirected edge between vertices u and v with weight w.
You are also given two vertices src and dest. Find the shortest path from src to dest.
If multiple shortest paths exist with the same total weight, return the one whose sequence of vertices is lexicographically smallest.
If no path exists between src and dest, return {-1}.
Note: The graph contains only positive-weighted edges, and the adjacency list follows 1-based indexing.
Examples:
Input: adj[][][] = [[[2, 2], [4, 1]], [[1, 2], [5, 5], [3, 4]], [[2, 4], [4, 3], [5, 1]], [[1, 1], [3, 3]], [[2, 5], [3, 1]]], src = 1, dest = 5
Output: [1, 4, 3, 5]
Explanation: The shortest path from vertex 1 to vertex 5 is 1 -> 4 -> 3 -> 5 with a total weight of 5.
Input: adj[][][] = [[[2, 1], [3, 1]], [[1, 1], [4, 1], [5, 2]], [[1, 1], [4, 1]], [[2, 1], [3, 1], [6, 1]], [[2, 2], [6, 1]], [[4, 1], [5, 1]]], src = 1, dest = 6
Output: [1, 2, 4, 6]
Explanation: There are two shortest paths from 1 to 6 with total weight 3: 1 -> 2 -> 4 -> 6 and 1 -> 3 -> 4 -> 6. 
Since [1, 2, 4, 6] is lexicographically smaller, it is returned.
Input: adj[][][] = [[[2, 4]], [[1, 4], [3, 2]], [[2, 2]], [[5, 1]], [[4, 1]]], src = 1, dest = 5
Output: [-1]
Explanation: Since there is no path between vertices 1 and 5, so return [-1].
Constraints:
2 ≤ adj.size() ≤ 5 * 104
1 ≤ adj[i][j][0], src, dest ≤ adj.size()
1 ≤ adj[i][j][1] ≤ 104
src != dest
*/

#include <bits/stdc++.h>
using namespace std;
vector<int> shortestPath(vector<vector<vector<int>>> &adj, int src, int dest)
{
    int V = adj.size();
    vector<int> dist(V + 1, INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[dest] = 0;
    pq.push({0, dest});
    while (!pq.empty())
    {
        int d = pq.top().first;
        int node = pq.top().second;
        pq.pop();
        if (d > dist[node])
            continue;
        for (auto &edge : adj[node - 1])
        {
            int adjNode = edge[0];
            int wt = edge[1];
            if (dist[node] + wt < dist[adjNode])
            {
                dist[adjNode] = dist[node] + wt;
                pq.push({dist[adjNode], adjNode});
            }
        }
    }
    if (dist[src] == INT_MAX)
        return {-1};
    vector<int> path = {src};
    int node = src;
    while (node != dest)
    {
        int nextNode = -1;
        for (auto &edge : adj[node - 1])
        {
            int adjNode = edge[0];
            int wt = edge[1];
            if (dist[adjNode] != INT_MAX && dist[node] == dist[adjNode] + wt)
            {
                if (nextNode == -1 || adjNode < nextNode)
                    nextNode = adjNode;
            }
        }
        node = nextNode;
        path.push_back(node);
    }
    return path;
}
int main()
{
    vector<vector<vector<int>>> adj = {{{2, 2}, {4, 1}},
                                       {{1, 2}, {5, 5}, {3, 4}},
                                       {{2, 4}, {4, 3}, {5, 1}},
                                       {{1, 1}, {3, 3}},
                                       {{2, 5}, {3, 1}}};
    int src = 1, dest = 5;
    vector<int> res = shortestPath(adj, src, dest);
    cout << "[";
    for (int i = 0; i < res.size(); i++)
    {
        cout << res[i];
        if (i + 1 != res.size())
            cout << ", ";
    }
    cout << "]" << endl;
    return 0;
}