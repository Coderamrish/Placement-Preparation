/*
Given a weighted directed graph of V vertices numbered from 0 to V - 1, represented by a 2D array edges[][], where each element edges[i] = {u, v, w} denotes a directed edge from vertex u to vertex v with cost w, along with three integers src, dst, and k.
Find the minimum cost to travel from src to dst using at most k intermediate nodes. If no such path exists, return -1.
Note: Since the graph is directed, the cost from vertex u to vertex v may differ from the cost from vertex v to vertex u.
Examples:
Input: V = 6, edges[][] = [[0, 1, 10], [1, 2, 20], [1, 3, 10], [2, 5, 30], [3, 4, 10], [4, 5, 10]], src = 0, dst = 5, k = 2
Output: 6
Explanation: Route marked with a red arrow takes cost = 10 + 10 + 10 + 10 = 40 using three nodes. Route marked with green arrow takes cost = 10 + 20 + 30 = 60 using two nodes. Since there can be at most 2 nodes, the answer will be 60.        
Input: V = 3, edges[][] = [[0, 1, 10], [0, 2, 50], [1, 2, 10]], src = 0, dst = 2, k = 1
Output: 20
Explanation: Since k is 1, the the green-colored path can be taken with a minimum cost of 20.              
Constraints:
1 ≤ V ≤ 100
0 ≤ edges.size() ≤ 104
0 ≤ src, dst, k < V
0 ≤ u, v < V
1 ≤ w ≤ 104
*/
#include <iostream>
#include <vector>
using namespace std;
int findCheapestCost(int V, vector<vector<int>> &edges, int src, int dst, int k)
{
    const int maxCost = 1000000;
    vector<int> cost(V, maxCost);
    cost[src] = 0;
    for (int i = 0; i <= k; i++)
    {
        vector<int> curr = cost;
        for (auto &edge : edges)
        {
            int u = edge[0];
            int v = edge[1];
            int wt = edge[2];
            if (cost[u] != maxCost)
            {
                curr[v] = min(curr[v], cost[u] + wt);
            }
        }
        cost = curr;
    }
    if (cost[dst] == maxCost)
        return -1;
    return cost[dst];
}
int main()
{
    int V = 6;
    vector<vector<int>> edges = {{0, 1, 10}, {1, 2, 20}, {2, 5, 30}, {1, 3, 10}, {3, 4, 10}, {4, 5, 10}};
    int src = 0;
    int dst = 5;
    int k = 2;
    cout << findCheapestCost(V, edges, src, dst, k) << endl;
    return 0;
}