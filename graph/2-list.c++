#include<iostream>
#include <vector>
#include<unordered_map>
#include<list>

using namespace std ;

class graph{

    public :
        unordered_map<int , list<int>> adj ;

        void addEdge(int u , int v , bool direction){
            adj[u].push_back(v) ;

            if(direction == 0){
                adj[v].push_back(u) ;
            }
        }

        void printAdj(){
            for(auto i: adj){
                cout << i.first << " -> " ;
                for(auto j: i.second){
                    cout << j << " , " ;
                }
                cout << endl ;
            }
        }
} ;

// int main(){

//     int n ;
//     cout << "Enter the number of nodes " << endl ;
//     cin >> n;

//     int m ;
//     cout << "Enter the number of edges " << endl ;
//     cin >> m ;

//     graph g ;

//     for(int i=  0 ; i< m ; i++){
//         int u , v ;
//         cin >> u >> v ;
//         g.addEdge(u,v , 0) ;
//     }

//     g.printAdj() ;

//     return 0 ;
// }

int main(){
    int n, m;
    cin >> n >> m;  // Read the number of vertices (n) and edges (m)
    
    vector<int> adj[n+1]; // Initialize the adjacency list with size n+1
    
    // Input edges
    for(int i = 0; i < m; i++){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Print adjacency list
    for(int i = 1; i <= n; i++){
        cout << i << "--> ";
        for(int j = 0; j < adj[i].size(); j++){
            cout << adj[i][j] << " ";
        }
        cout << endl;
    }
    return 0;
}