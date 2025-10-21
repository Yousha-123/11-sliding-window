#include <bits/stdc++.h>
using namespace std;

bool solution(string &moves) {
    int x = 0, y = 0;
    set<pair<int,int> > visited;
    visited.insert({0,0});

    int turns = 0;
    char prev = moves[0];

    for(int i = 0; i < moves.size(); i++) {
        char move = moves[i];

        if(move == '^') y++;
        else if(move == 'v') y--;
        else if(move == '>') x++;
        else if(move == '<') x--;

        if(visited.count({x,y}) && !(x == 0 && y == 0 && i == moves.size()-1)) {
            return false;
        }
        visited.insert({x,y});

        if(move != prev) {
            turns++;
            prev = move;
        }
    }

    if(x == 0 && y == 0 && turns == 4) {
        return true;
    }
    return false;
}

int main() {
    string moves = "^^>>vv<<";
    // cin >> moves;
    cout << (solution(moves) ? "true" : "false") << endl;
    return 0;
}