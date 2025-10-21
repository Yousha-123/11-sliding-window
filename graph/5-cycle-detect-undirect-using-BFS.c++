#include<bits/stdc++.h> 
#include <vector>
#include <queue>

using namespace std;

vector<int> parent;
vector<int> rankArray;

// BFS function to detect cycle in an undirected graph
bool bfs(vector<int> adj[], int u, vector<bool>& visited) {
    queue<pair<int, int>> que;
    que.push({u, -1});
    visited[u] = true;

    while (!que.empty()) {
        pair<int, int> P = que.front();
        que.pop();

        int source = P.first;
        int parent = P.second;

        for (int &v : adj[source]) {
            if (!visited[v]) {
                visited[v] = true;
                que.push({v, source});
            } else if (v != parent) {
                return true; // Cycle detected
            }
        }
    }
    return false; // No cycle detected
}

// Function to check for cycle in the graph using BFS
bool isCycleBFS(int V, vector<int> adj[]) {
    vector<bool> vis(V, false);

    for (int i = 0; i < V; i++) {
        if (!vis[i]) {
            if (bfs(adj, i, vis)) {
                return true; // Cycle detected
            }
        }
    }
    return false; // No cycle detected
}

// Function to find the parent of a node
int find(int x) {
    if (x == parent[x]) {
        return x;
    }
    return parent[x] = find(parent[x]); // Path compression
}

// Function to perform union of two subsets
void unionSets(int x, int y) {
    int x_parent = find(x);
    int y_parent = find(y);

    if (x_parent == y_parent) {
        return;
    }

    // Union by rank
    if (rankArray[x_parent] > rankArray[y_parent]) {
        parent[y_parent] = x_parent;
    } else if (rankArray[x_parent] < rankArray[y_parent]) {
        parent[x_parent] = y_parent;
    } else {
        parent[x_parent] = y_parent;
        rankArray[y_parent]++;
    }
}

// Function to detect cycle in a graph using Union-Find
bool detectCycleUnionFind(int v, vector<int> adj[]) {
    for (int u = 0; u < v; u++) {
        for (int &v : adj[u]) {
            if (u < v) {
                int parent_u = find(u);
                int parent_v = find(v);

                if (parent_u == parent_v) {
                    return true; // Cycle detected
                }
                unionSets(u, v);
            }
        }
    }
    return false; // No cycle detected
}

int main() {
    int m, n;
    cin >> m >> n;

    vector<int> adj[m];
    for (int i = 0; i < n; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Check for cycle using BFS approach
    if (isCycleBFS(m, adj)) {
        cout << "Cycle detected using BFS" << endl;
    } else {
        cout << "No cycle detected using BFS" << endl;
    }

    // Initialize parent and rankArray arrays for Union-Find
    parent.resize(m);
    rankArray.resize(m, 0);
    for (int i = 0; i < m; i++) {
        parent[i] = i;
    }

    // Check for cycle using Union-Find approach
    if (detectCycleUnionFind(m, adj)) {
        cout << "Cycle detected using Union-Find" << endl;
    } else {
        cout << "No cycle detected using Union-Find" << endl;
    }

    return 0;
}