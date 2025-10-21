#include<iostream>
#include<vector>
#include<algorithm>

using namespace std ;

// bool myComparator(int a , int b){
//     if(a > b) return true ;

//     return false ;
// }

// bool myComparator(pair<int,int> p1 , pair<int,int> p2){
//     if(p1.first == p2.first){
//         if(p1.second > p2.second) return true ;

//         return false ;

//         // return p1.second > p2.second ;
//     }
    
//     if(p1.first > p2.first) return true ;

//     return false ;

//     // return p1.first > p2.first ;
// }

void print(vector<int>& vec){
    for(int &x : vec){
        cout << x << " " ;
    }
}

// void print(vector<pair<int ,int>>& vec){
//     for(pair<int,int> &p : vec){
//         cout << p.first << " , " << p.second << " : ";
//     }
//     cout << endl ;
// }

class myComparator{
public:
    bool operator()(int a , int b){
        return a > b ;
    }
} ;

int main(){
    vector<int> vec = {1, 3, 5 ,6 , 2} ;

    // vector<pair<int,int>> vec = {{2,3} ,{ 2 , 4} ,{3,1}} ;

    // sort(vec.begin() , vec.end() , myComparator) ;
    // sort(vec.begin(),vec.end()) ;

    // sort(vec.begin(),vec.end() , myComparator) ;
    // sort(vec.begin(),vec.end() , myComparator()) ;

    sort(begin(vec) , end(vec),[](int a ,int b){
        return a > b ;
    }) ;

    print(vec) ;
}