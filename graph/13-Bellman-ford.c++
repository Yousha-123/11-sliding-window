#include <iostream>
#include <vector>

using namespace std;

vector<int> bellman_ford(int V, vector<vector<int>>& edges, int S) {
    vector<int> result(V, 1e8); // Use a large value to represent infinity
    result[S] = 0; // Distance to the source is 0

    // Relax all edges V-1 times
    for (int count = 1; count < V; count++) {
        for (auto &edge : edges) {
            int u = edge[0];
            int v = edge[1];
            int w = edge[2];

            if (result[u] != 1e8 && result[u] + w < result[v]) {
                result[v] = result[u] + w;
            }
        }
    }

    // Check for negative weight cycles
    for (auto &edge : edges) {
        int u = edge[0];
        int v = edge[1];
        int w = edge[2];

        if (result[u] != 1e8 && result[u] + w < result[v]) {
            return {-1}; // Negative weight cycle found
        }
    }
    return result;
}

int main() {
    int V, E; // Number of vertices and edges
    cout << "Enter the number of vertices: ";
    cin >> V;
    cout << "Enter the number of edges: ";
    cin >> E;

    vector<vector<int>> edges(E, vector<int>(3));

    cout << "Enter the edges (format: u v w) where u and v are vertices and w is the weight:\n";
    for (int i = 0; i < E; ++i) {
        cin >> edges[i][0] >> edges[i][1] >> edges[i][2];
    }

    int S; // Source vertex
    cout << "Enter the source vertex: ";
    cin >> S;

    vector<int> result = bellman_ford(V, edges, S);

    if (result[0] == -1) {
        cout << "Negative weight cycle detected." << endl;
    } else {
        cout << "Vertex distances from source vertex " << S << " are:" << endl;
        for (int i = 0; i < V; ++i) {
            cout << "Vertex " << i << " : " << result[i] << endl;
        }
    }

    return 0;
}