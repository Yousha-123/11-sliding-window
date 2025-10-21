#include<iostream>
#include<vector>
#include<queue>

using namespace std ;

bool BFS(int N , vector<int> adj[]){
    vector<int> indegree(N,0) ;

    queue<int> que ;

    for(int u = 0 ; u< N ; u++){
        for(int &v : adj[u]){
            indegree[v]++ ;
        }
    }
    int count = 0 ;

    for(int i = 0 ; i<N ; i++){
        if(indegree[i] == 0){
            que.push(i) ;
            count++ ;
        }
    }

    while(!que.empty()){
        int u = que.front() ;
        que.pop() ;
        for(int &v : adj[u]){
            indegree[v]-- ;

            if(indegree[v] == 0){
                que.push(v) ;
                count++ ;
            }
        }
    }

    if(count == N){
        return false ;
    }

    return true ;
}

int main(){
    int n ,  m ;
    cin >> n >> m ;

    vector<int> adj[m+1] ;
    for(int i = 0 ; i<m ; i++){
        int u , v ; 
        cin >> u >> v ;
        adj[u].push_back(v) ;
    }

    cout << BFS(n,adj) ;
}