/*
Given a directed special graph where each vertex has at most one outgoing edge, find the length of the longest cycle in the graph.  The graph is given as adjacency list adj[][].

Return -1 if the graph contains no cycle.

Examples:

Input: adj[][] = [[5], [0], [4], [1], [6], [6], [3]]

Output: 5
Explanation: The longest cycle in the graph is: 0 -> 5 -> 6 -> 3 -> 1 -> 0.The cycle contains 5 distinct vertices, so its length is 5.
Input: adj[][] = [[1], [2], [3], [0], [1], [4], [2], [6]]

Output: 4
Explanation: The longest cycle in the graph is: 0 -> 1 -> 2 -> 3 -> 0. Therefore, the longest cycle has length 4.
Constraints:

1 ≤ adj.size() ≤ 104
0 ≤ adj[i][j] < adj.size()
Each vertex has at most one outgoing edge.
*/

#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;
int longestCycle(vector<vector<int>> &adj)
{
    int V = adj.size();
    vector<bool> visited(V, false);
    vector<int> indegree(V, 0);
    for (int u = 0; u < V; u++)
    {
        for (int nbr : adj[u])
        {
            indegree[nbr]++;
        }
    }
    queue<int> q;
    for (int i = 0; i < V; i++)
    {
        if (indegree[i] == 0)
        {
            q.push(i);
        }
    }
    while (!q.empty())
    {
        int node = q.front();
        q.pop();
        visited[node] = true;

        for (int nbr : adj[node])
        {
            indegree[nbr]--;
            if (indegree[nbr] == 0)
            {
                q.push(nbr);
            }
        }
    }
    int ans = -1;
    for (int i = 0; i < V; i++)
    {
        if (!visited[i])
        {
            int count = 0;
            int node = i;
            while (!visited[node])
            {
                visited[node] = true;
                count++;
                if (!adj[node].empty())
                {
                    node = adj[node][0];
                }
                else
                {
                    break;
                }
            }
            ans = max(ans, count);
        }
    }
    return ans;
}
int main()
{
    vector<vector<int>> adj = {{5}, {0}, {4}, {1}, {6}, {6}, {3}};
    int result = longestCycle(adj);
    cout << result << endl;
    return 0;
}