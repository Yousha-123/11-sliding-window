#include<iostream>
#include<vector>
#include<queue>

using namespace std ;

vector<int> topoSort(int N , vector<int> adj[]){
    vector<int> indegree(N,0) ;

    queue<int> que ;
    
    for(int u = 0 ; u < N ; u++){
        for(auto& v : adj[u]){
            indegree[v]++ ;
        }
    }

    for(int i = 0 ; i<N ; i++){
        if(indegree[i] == 0){
            que.push(i) ;
        }
    }

    vector<int> result ;
    while(!que.empty()){
        int u = que.front() ;
        result.push_back(u) ;
        que.pop() ;

        for(int& v : adj[u]){
            indegree[v]-- ;

            if(indegree[v] == 0){
                que.push(v) ;
            }
        }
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