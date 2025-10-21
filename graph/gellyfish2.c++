#include<bits/stdc++.h>
using namespace std ;

int main(){
    int t  ;
    cin >> t ;

    while(t--){
        int n ;
        cin >> n ;
        vector<int> v(n) ;
        for(int i = 0 ; i < v.size() ; i++){
           cin >> v[i] ;
        }

        int maxi = *max_element(v.begin(),v.end()) ;

        int idx = -1 ;

        for(int i = 0 ; i < v.size() ; i++){
            if(v[i] == maxi){
                idx = i ;
                break ;
            }
        }

        int i = idx ;

        bool check = true ;

        while(i > 0){
            if(v[i - 1] > v[i]){
                check = false ;
                break ;
            }
            i-- ;
        }

        while(idx < v.size() - 1){
            if(v[idx + 1] > v[idx]){
                check = false ;
            }
            idx++ ;
        }

        cout << check << endl ;
    }
    
}