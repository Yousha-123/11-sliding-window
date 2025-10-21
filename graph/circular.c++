#include<bits/stdc++.h>
using namespace std ;

int main(){
    int t ;
    cin >> t ;

    while(t--){
        int n ;
        cin >> n ;

        vector<int> arr(n) ;

        for(int i=0 ; i<n ; i++){
            cin >> arr[i] ;
        }

        sort(arr.begin(),arr.end()) ;

        if(n %2 == 1){
            cout << "NO" << endl ;
            continue ;
        } 

        vector<int> v ;

        int i = 0 , j = n-1 ; 

        while(i <= j){
            v.push_back(arr[i]) ;
            v.push_back(arr[j]) ;
            i++ ;
            j-- ;
        }
        v.push_back(arr[0]) ;
        reverse(v.begin(),v.end()) ;
        v.push_back(arr[n-1]) ;
        reverse(v.begin(),v.end()) ;

        bool find = false ;
        
        for(int i = 1 ; i < n ; i++){  
            if(i % 2 != 0){
                if(v[i] >= v[i-1] && v[i] <= v[i+1]){
                    cout << "NO" << endl ;
                    find = true ;
                    break ; 
                }
                else if(v[i] <= v[i-1] && v[i] >= v[i+1]){
                    cout << "NO" << endl ;
                    find = true ;
                    break ;
                } 
            }
            else{
                if(v[i] <= v[i-1] && v[i] >= v[i+1]){
                    cout << "NO" << endl ;
                    find = true ;
                    break ; 
                }
                else if(v[i] >= v[i-1] && v[i] <= v[i+1]){
                    cout << "NO" << endl ;
                    find = true ;
                    break ;
                } 
            }
        }

        if(find ==  true){
            continue ;
        }
        cout << "YES" << endl ;
        for(int i = 1 ; i <= n ; i++){
            cout << v[i] << " " ;
        }
        cout << endl ;
    }
    return 0 ;
}