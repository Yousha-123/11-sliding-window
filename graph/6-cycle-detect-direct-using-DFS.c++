#include<iostream>
#include <vector>
using namespace std ;

bool dfs(vector<int> adj[] , int u , vector<bool> &vis , vector<bool> &inRecursion){
    vis[u] = true ;
    inRecursion[u] = true ;

    for(int &v : adj[u]){
        // if not visited then we check for cycle 
        if(vis[v] == false){
            if(dfs(adj , v , vis , inRecursion)){
                return true ;
            }
        }
        else if(inRecursion[v] == true){
            return true ;  
        }
    }
    inRecursion[u] = false ;
    return false ;
}

bool isCycle(int V , vector<int> adj[]){
    vector<bool> vis(V,false) ;
    vector<bool> inRecursion(V,false) ;
    for(int i = 0 ; i < V ; i++){
        if(!vis[i]){
            bool f = dfs(adj , i , vis , inRecursion) ;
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
    }

    cout << isCycle(n , adj) ;
}