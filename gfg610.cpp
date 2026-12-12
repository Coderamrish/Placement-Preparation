/*
Given an undirected graph with tree characteristics, consisting of V vertices numbered from 0 to V-1, represented by an adjacency list adj[][], where adj[u] contains all vertices connected to vertex u.
Any vertex can be chosen as the root of the tree. Find all the vertices that, when chosen as the root, result in the minimum possible height of the tree.
Note: The height of a rooted tree is defined as the maximum number of edges on the path from the root to any leaf node. Return the resulting vertices in any order.
Examples: 
Input: adj[][] = [[2], [2], [0, 1, 3], [2, 4], [3]]
Output: [2, 3]
Explanation: If we choose vertices 2 or 3 as the root, the resulting tree has the minimum possible height, which is 2.
Input: adj[][] = [[1, 2, 3], [0], [0], [0]]
Output: [0]
Explanation: Only vertex 0 as root gives the minimum possible height, which is 1.
Constraints:
1 ≤ adj.size() ≤ 105
0 ≤ adj[i][j] < adj.size()
*/

#include <iostream>
#include <queue>
#include <vector>
using namespace std;
vector<int> minHeightRoot(vector<vector<int>> &adj)
{
    int V = adj.size();
    if (V < 2)
    {
        vector<int> centroids;
        for (int i = 0; i < V; i++)
            centroids.push_back(i);
        return centroids;
    }
    vector<int> deg(V);
    for (int i = 0; i < V; i++)
        deg[i] = adj[i].size();
    queue<int> leaves;
    for (int i = 0; i < V; i++)
        if (deg[i] == 1)
            leaves.push(i);
    int remNodes = V;
    while (remNodes > 2)
    {
        int leafCount = leaves.size();
        remNodes -= leafCount;
        for (int i = 0; i < leafCount; i++)
        {
            int leaf = leaves.front();
            leaves.pop();
            for (int neighbor : adj[leaf])
            {
                deg[neighbor]--;
                if (deg[neighbor] == 1)
                    leaves.push(neighbor);
            }
            deg[leaf] = 0;
        }
    }
    vector<int> result;
    while (!leaves.empty())
    {
        result.push_back(leaves.front());
        leaves.pop();
    }
    return result;
}
int main()
{
    vector<vector<int>> adj = {{2}, {2}, {0, 1, 3}, {2, 4}, {3}};
    vector<int> result = minHeightRoot(adj);
    for (int r : result)
        cout << r << " ";
    cout << endl;
    return 0;
}