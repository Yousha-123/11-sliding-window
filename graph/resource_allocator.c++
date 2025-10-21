#include<bits/stdc++.h>
using namespace std ;

int dp[501] ;

int solve(vector<int> arr , int length){
    if(length == 0){
        return 0 ;
    }

    if(length < 0){
        return INT_MIN ;
    }
    
    int mini = INT_MIN ;

    if(dp[length] != -1){
        return dp[length] ;
    }

    for(int i = 0 ; i<arr.size() ; i++){
        mini = max(mini , arr[i] + solve(arr , length - (i+1))) ;
    }

    return dp[length] =  mini ;
}

int main(){
    int n ;
    cin >> n ;

    vector<int> arr(n) ;

    for(int i = 0 ; i < n ; i++){
        cin >> arr[i] ;
    } 

    memset(dp , -1 , sizeof(dp)) ;

    return solve(arr , n) ;
}