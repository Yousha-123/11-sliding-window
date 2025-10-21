#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

vector<int> parent;
vector<int> rankArr;   

int find(int x) {
    if (x == parent[x]) {
        return x;
    }
    return parent[x] = find(parent[x]);  
}

void Union(int x, int y) {
    int x_parent = find(x);
    int y_parent = find(y);

    if (x_parent == y_parent) {
        return;
    }

    // Union by rankArr
    if (rankArr[x_parent] > rankArr[y_parent]) {
        parent[y_parent] = x_parent;
    } else if (rankArr[x_parent] < rankArr[y_parent]) {
        parent[x_parent] = y_parent;
    } else {
        parent[x_parent] = y_parent;
        rankArr[y_parent]++;
    }
}

int Kruskal(vector<vector<int>>& vec) {
    int sum = 0;
    for (auto& temp : vec) {
        int u = temp[0];
        int v = temp[1];
        int wt = temp[2];

        int parent_u = find(u);
        int parent_v = find(v);

        if (parent_u != parent_v) {
            Union(u, v);
            sum += wt;
        }
    }

    return sum;
}

int spanningTree(int V, vector<vector<int>> adj[]) {
    parent.resize(V);
    rankArr.resize(V, 0); 

    for (int i = 0; i < V; i++) {
        parent[i] = i;
    }

    vector<vector<int>> vec;

    for (int u = 0; u < V; u++) {
        for (auto& tmp : adj[u]) {
            int v = tmp[0];
            int wt = tmp[1];
            vec.push_back({u, v, wt});
        }
    }

    sort(vec.begin(), vec.end(), [](vector<int>& vec1, vector<int>& vec2) {
        return vec1[2] < vec2[2];
    });

    return Kruskal(vec);
}

int main() {
    int V, E;
    cin >> V >> E;

    vector<vector<int>> adj[V];

    for (int i = 0; i < E; i++) {
        int u, v, wt;
        cin >> u >> v >> wt;

        adj[u].push_back({v, wt});
        adj[v].push_back({u, wt});  // For undirected graph
    }

    int result = spanningTree(V, adj);
    cout << "Minimum Spanning Tree Weight: " << result << endl;

    return 0;
}