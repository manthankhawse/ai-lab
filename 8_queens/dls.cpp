#include <bits/stdc++.h>
using namespace std;

int n=8;
vector<int> board(8,-1);

bool safe(int r,int c){
    for(int i=0;i<r;i++){
        if(board[i]==c || abs(board[i]-c)==abs(i-r))
            return false;
    }
    return true;
}

bool dls(int row,int depth){
    if(depth<0) return false;
    if(row==n){
        cout<<"Solution Found\n";
        return true;
    }

    for(int col=0;col<n;col++){
        if(safe(row,col)){
            board[row]=col;
            if(dls(row+1,depth-1)) return true;
        }
    }
    return false;
}

int main(){
    dls(0,3);
}