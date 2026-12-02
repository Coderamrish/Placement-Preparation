/*
Given an undirected graph represented by an adjacency list adj[][], check whether the graph is bipartite or not.
A bipartite graph is a graph whose vertices can be colored using two colors such that no two adjacent vertices have the same color. Equivalently, the vertices can be divided into two disjoint sets such that:
Every edge connects a vertex from one set to a vertex in the other set.
No edge connects two vertices within the same set.
Examples:
Input: adj[][] = [[1], [0, 2], [1]]
Bipartite-Graph
Output: true
Explanation: The vertices can be colored using two colors such that every pair of adjacent vertices has different colors.
Input: adj[][] = [[3, 2], [2], [0, 1, 3], [0, 2]]
Output: false 
Explanation: The vertices form a triangle, so it is not possible to color them using two colors without two adjacent vertices having the same color.
Constraints:
2 ≤ adj.size() ≤ 5 * 104
0 ≤ adj[i][j] < adj.size()
*/
#include <iostream>
#include <queue>
#include <vector>
using namespace std;
bool isBipartite(vector<vector<int>> &adj)
{
    int V = adj.size();
    vector<int> color(V, -1);
    queue<int> q;
    for (int i = 0; i < V; i++)
    {
        if (color[i] == -1)
        {
            color[i] = 0;
            q.push(i);
            while (!q.empty())
            {
                int u = q.front();
                q.pop();
                for (auto &v : adj[u])
                {
                    if (color[v] == -1)
                    {
                        color[v] = 1 - color[u];
                        q.push(v);
                    }
                    else if (color[v] == color[u])
                    {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}
int main()
{
    vector<vector<int>> adj = {{1}, {0, 2}, {1}};
    if (isBipartite(adj))
        cout << "true";
    else
        cout << "false";
    return 0;
}