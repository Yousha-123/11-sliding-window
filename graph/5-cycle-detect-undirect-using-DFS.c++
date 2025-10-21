#include<iostream>
#include <vector>
using namespace std ;

bool dfs(vector<int> adj[] , int src , vector<bool> &vis , int parent){
    vis[src] = true ;
    for(auto& v : adj[src]){
        if(v == parent) continue ;
 
        if(vis[v] == true){
            return true ;
        }

        if(dfs(adj , v , vis , src)){
            return true ;
        }
    }
    return false ;
}

bool isCycle(int V , vector<int> adj[]){
    vector<bool> vis(V,false) ;
    for(int i = 0 ; i < V ; i++){
        if(!vis[i]){
            bool f = dfs(adj , i , vis , -1) ;
            if(f) return true ;
        }
    }
    return false ;
}

int main(){
    int n , m ;
    cin >> n >> m ;
    
    vector<int> adj[n+1] ;

    for(int i = 0 ; i<n ; i++){
        int u , v ;
        cin >> u >> v ;
        adj[u].push_back(v) ;
        adj[v].push_back(u) ;
    }

    cout << isCycle(n , adj) ;
}