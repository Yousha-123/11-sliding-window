#include<bits/stdc++.h>
using namespace std ;

class Hero{

    private :
    //properties  
    int health ; 

    public:
    char level ;

    void print(){
        cout << level << endl ;
    }

    int getHealth(){
        return health ;
    }

    char getLevel(){
        return level ;
    }

    void setHealth(int h){
        health = h ;
    }
 
    void setLevel(char ch){
        level = ch ;
    }

} ;

int main(){

    // Hero h1 ;
    Hero ramesh ;

    cout << "Ramesh health is : " << ramesh.getHealth() << endl ;
    // ramesh.health = 70 ;
    ramesh.setHealth(70) ;
    cout << "Ramesh health is : " << ramesh.getHealth() << endl ;

    ramesh.level = 'A' ;

    // cout << "health is : " << ramesh.health << endl ;
    cout << "level is : " << ramesh.level << endl ;

    // cout << "size : " << sizeof(h1) << endl ;
    return 0 ;
}