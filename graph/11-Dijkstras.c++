#include<iostream>
#include<vector>
#include<queue>
#include<climits>
#include <set>
using namespace std;

vector<int> dijkstra(int V, vector<vector<pair<int, int>>>& adj, int source) {
    // Priority queue to store (distance, node) pairs
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    // Result vector to store the shortest distances
    vector<int> result(V, INT_MAX);

    result[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        int d = pq.top().first;
        int node = pq.top().second;
        pq.pop();
  
        for (auto& vec : adj[node]) {
            int adjNode = vec.first;
            int wt = vec.second;

            if (d + wt < result[adjNode]) {
                result[adjNode] = d + wt;
                pq.push({result[adjNode], adjNode});
            }
        }
    }
    return result;
}

vector<int> dijkstras(int V, vector<vector<pair<int, int>>>& adj, int source) {
    set<pair<int,int>> st ;
    // Result vector to store the shortest distances
    vector<int> result(V, INT_MAX);

    result[source] = 0;
    st.insert({0, source});

    while (!st.empty()) {
        auto &it = *st.begin() ;
        int d = it.first ;
        int node = it.second ;
        st.erase(it) ;

        for(auto &vec : adj[node]){
            int adjNode = vec.first ;
            int dist = vec.second ;

            if(d + dist < result[adjNode]){
                if(result[adjNode] != INT_MAX){
                    st.erase({result[adjNode] , adjNode}) ;
                }
                result[adjNode] = d + dist ;
                st.insert({d+dist , adjNode}) ;
            }
        }
    }
    return result;
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int>>> adj(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w}); // For undirected graph, remove this line for directed graph
    }

    int source;
    cin >> source;

    vector<int> distances = dijkstra(n, adj, source);

    for (int i = 0; i < n; i++) {
        if (distances[i] == INT_MAX) {
            cout << "INF ";
        } else {
            cout << distances[i] << " ";
        }
    }
    cout << endl;

    return 0;
}