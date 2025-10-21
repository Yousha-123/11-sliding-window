#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>  // For reverse()

using namespace std;

// Function to find the shortest path
vector<int> shortestPath(int n, int m, vector<vector<pair<int, int>>>& adj) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> result(n + 1, INT_MAX);
    vector<int> parent(n + 1);

    for (int i = 1; i <= n; i++) {
        parent[i] = i;
    }

    result[1] = 0;
    pq.push({0, 1});

    while(!pq.empty()) {
        int d = pq.top().first;
        int node = pq.top().second;
        pq.pop();

        for (auto& it : adj[node]) {
            int adjNode = it.first;
            int dist = it.second;

            if (d + dist < result[adjNode]) {
                result[adjNode] = d + dist;
                pq.push({d + dist, adjNode});
                parent[adjNode] = node;
            }
        }
    }

    int destNode = n;
    vector<int> path;
    if (result[destNode] == INT_MAX) {
        return {-1};
    }

    while (parent[destNode] != destNode) {
        path.push_back(destNode);
        destNode = parent[destNode];
    }
    path.push_back(1); 

    reverse(begin(path), end(path));
    return path;
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int>>> adj(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    vector<int> path = shortestPath(n, m, adj);

    if (path.size() == 1 && path[0] == -1) {
        cout << "No path found" << endl;
    } else {
        for (int node : path) {
            cout << node << " ";
        }
        cout << endl;
    }

    return 0;
}