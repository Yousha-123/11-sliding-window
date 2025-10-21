#include<iostream>
#include <vector>

using namespace std ;

void solve(int src , vector<int> &vis , vector<int> adj[] , vector<int> &v){
    vis[src] = 1 ;
    v.push_back(src) ;
    for(auto x : adj[src]){
        if(!vis[x]){
            solve(x , vis , adj , v) ;
        }
    }
}

vector<int> DFSofgraph(int n , vector<int> adj[]){
    vector<int> v ;
    v.clear() ;
    vector<int> vis(n , 0) ;
    solve(0,vis , adj , v ) ;
    return v ;
}

int main(){
    int n, m;
    cin >> n >> m;   
    
    vector<int> adj[n+1];  

    for(int i = 0; i < m; i++){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
 
    vector<int> dfsTraversal = DFSofgraph(n, adj);
 
    for(int node : dfsTraversal) {
        cout << node << " ";
    }
    cout << endl;
    
    return 0 ;
}