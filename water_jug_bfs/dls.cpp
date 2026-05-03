#include <bits/stdc++.h>
using namespace std;

set<pair<int,int>> vis;
int J1=4,J2=3,target=2;

bool dls(int x,int y,int depth){
    if(depth<0) return false;
    if(x==target || y==target){
        cout<<"Reached: ("<<x<<","<<y<<")\n";
        return true;
    }

    vis.insert({x,y});

    vector<pair<int,int>> next;
    next.push_back({J1,y});
    next.push_back({x,J2});
    next.push_back({0,y});
    next.push_back({x,0});

    int p=min(x,J2-y);
    next.push_back({x-p,y+p});
    p=min(y,J1-x);
    next.push_back({x+p,y-p});

    for(auto [nx,ny]:next){
        if(!vis.count({nx,ny}) && dls(nx,ny,depth-1))
            return true;
    }
    return false;
}

int main(){
    dls(0,0,3);
}
