#include <iostream>
#include <vector>
#include <queue>

using namespace std;

typedef pair<int, int> P;

int spanningTree(int V, vector<vector<int>> adj[]) {
    priority_queue<P, vector<P>, greater<P>> pq;
    pq.push({0, 0});
    vector<bool> inMST(V, false);
    int sum = 0;

    while (!pq.empty()) {
        auto p = pq.top();
        pq.pop();

        int wt = p.first;
        int node = p.second;

        if (inMST[node] == true) {
            continue;
        }

        inMST[node] = true;
        sum += wt;

        for (auto &tmp : adj[node]) {
            int neighbour = tmp[0];
            int neighbour_wt = tmp[1];

            if (inMST[neighbour] == false) {
                pq.push({neighbour_wt, neighbour});
            }
        }
    }

    return sum;
}

int main() {
    int V, E;
    cout << "Enter the number of vertices: ";
    cin >> V;
    cout << "Enter the number of edges: ";
    cin >> E;

    vector<vector<int>> adj[V];
    cout << "Enter the edges (format: u v w) where u and v are vertices and w is the weight:\n";
    for (int i = 0; i < E; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w}); // Since the graph is undirected
    }

    int mstWeight = spanningTree(V, adj);
    cout << "The weight of the Minimum Spanning Tree is: " << mstWeight << endl;

    return 0;
}
