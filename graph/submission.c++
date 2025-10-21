#include<iostream>
#include<vector>

using namespace std ;

int main(){
    int n ; 
    cin >> n ;

    vector<int> S(n) ;
    for(int i = 0 ; i < n ; i++){
        cin >> S[i] ;
    }

    vector<int> freq(60,0) ;
    for(int x : S){
        freq[x]++ ;
    }

    int ans = 0 ;
    int cnt2 = min(freq[0],freq[1]) ;
    ans += cnt2*2 ;
    freq[0] -= cnt2 ;
    freq[1] -= cnt2 ;

    int cnt1 = freq[0] ;
    ans += cnt1 ;
    freq[0] = 0 ;

    for(int i = 0 ; i < 60 ; i++){
        if(freq[i] > 0){
            ans+= i*freq[i] ;
        }
    }

    cout << ans << endl ;
    return 0 ;
}