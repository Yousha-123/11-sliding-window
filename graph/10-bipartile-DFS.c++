#include<iostream>
#include <vector>
using namespace std ;

bool checkBipartileDFS(vector<int> adj[] , int curr , vector<int> color , int currColor){
    color[curr] = currColor ;

    for(int &v : adj[curr]){
        if(color[v] == color[curr]){
            return false ;
        }

        if(color[v] == -1){

            int colorOfV = 1 - currColor ;

            if(checkBipartileDFS(adj , v , color , colorOfV) == false){
                return false ;
            }
        }
    }
    return true ; 
}

bool isBipartile(int V , vector<int> adj[]){
    vector<int> color(V,-1) ; // no node colored in the start

    // red = 1 
    // green  = 0 
    for(int i = 0 ; i < V ; i++){
        if(color[i] == -1){
            if(checkBipartileDFS(adj , i , color , 1) == false){
                return false ;
            }
        }
    }
    return true ;
}

int main(){
    int n , m ;
    cin >> n >> m ;

    vector<int> adj[m+1] ;
    for(int i = 0 ; i<m ; i++){
        int u , v ;
        cin >> u >> v ;
        adj[u].push_back(v) ;
        adj[v].push_back(u) ;
    }

    cout << isBipartile(n , adj) ;
}