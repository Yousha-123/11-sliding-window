#include<iostream>
#include<vector>
#include<stack>

using namespace std ;

void DFS(vector<int> adj[] , int u  , vector<bool> &visited , stack<int>& st){
    visited[u] = true ;

    for(int &v : adj[u]){
        if(!visited[v]){
            DFS(adj , v , visited , st) ;
        }
    }
    st.push(u) ;
}

vector<int> topoSort(int V , vector<int> adj[]){
    vector<bool> visited(V,false) ;
    stack<int> st ; 

    for(int i = 0 ; i < V ; i++){
        if(!visited[i]){
            DFS(adj , i , visited , st) ;
        }
    }

    vector<int> result ;
    while(!st.empty()){
        result.push_back(st.top()) ;
        st.pop() ;
    }
    return result ;
}

int main(){
    int n , m ;
    cin >> n >> m ;

    vector<int> adj[m+1] ;
    for(int i = 0 ; i<m ; i++){
        int u , v ;
        cin >> u >> v ;
        adj[u].push_back(v) ;
    }

    vector<int> ans = topoSort(n,adj) ;
    for(int node : ans) {
        cout << node << " ";
    }

    return 0 ;
}