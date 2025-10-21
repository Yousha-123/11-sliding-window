#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;

pair<int, vector<int>> findMaxCapacity(int n, vector<tuple<int, int, int>>& links, int s, int t) {
    vector<vector<pii>> adj(n);

    for (auto& link : links) {
        int u, v, c;
        tie(u, v, c) = link;
        adj[u].push_back({v, c});
        adj[v].push_back({u, c});
    }

    vector<bool> visited(n, false);
    vector<int> parent(n, -1);
    vector<int> maxcap(n, -1);
    priority_queue<tuple<int, int, int>> pq;

    visited[s] = true;
    for (auto& nbr : adj[s]) {
        int v = nbr.first;
        int c = nbr.second;
        maxcap[v] = c;
        parent[v] = s;
        pq.push(make_tuple(c, v, s));
    }

    while (!pq.empty()) {
        tuple<int, int, int> top = pq.top(); pq.pop();
        int cap = get<0>(top);
        int u = get<1>(top);
        int p = get<2>(top);

        if (visited[u]) continue;
        visited[u] = true;
        parent[u] = p;

        if (u == t) break;

        for (size_t i = 0; i < adj[u].size(); ++i) {
            int v = adj[u][i].first;
            int edge_cap = adj[u][i].second;
            if (!visited[v]) {
                int mincap = min(cap, edge_cap);
                if (mincap > maxcap[v]) {
                    maxcap[v] = mincap;
                    pq.push(make_tuple(mincap, v, u));
                }
            }
        }
    }

    vector<int> path;
    if (maxcap[t] == -1) return {0, path};

    for (int cur = t; cur != -1; cur = parent[cur])
        path.push_back(cur);

    reverse(path.begin(), path.end());
    return {maxcap[t], path};
}

int main() { 
    int n = 4;
    vector<tuple<int, int, int>> links = {
        {0,1,30}, {0,3,10}, {1,2,40}, {2,3,50}, {0,1,60}, {1,3,50}
    };
    int s = 0, t = 3;

    auto result = findMaxCapacity(n, links, s, t);
    int maxPacketSize = result.first;
    vector<int> route = result.second;

    cout << "(" << maxPacketSize << ", [";
    for (size_t i = 0; i < route.size(); ++i) {
        cout << route[i];
        if (i + 1 < route.size()) cout << ",";
    }
    cout << "])" << endl;

    return 0;
}
