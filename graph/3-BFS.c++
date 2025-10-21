#include<iostream>
#include <vector>
#include <queue>

using namespace std ;

vector<int> BFSofgraph(int n , vector<int> adj[]){
    vector<int> v ;
    queue<int> q ;
    q.push(0) ;
    vector<int> vis(n,0) ;
    vis[0] = 1 ;

    while(!q.empty()){
        int td = q.front() ;
        q.pop() ;
        v.push_back(td) ;
        for(auto x : adj[td]){
            if(!vis[x]){
                vis[x] = 1 ;
                q.push(x) ;
            }
        }
    }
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
 
    vector<int> bfsTraversal = BFSofgraph(n, adj);
 
    for(int node : bfsTraversal) {
        cout << node << " ";
    }
    cout << endl;
    
    return 0 ;
}