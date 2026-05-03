#include <bits/stdc++.h>
using namespace std;

set<tuple<int,int,int>> vis;
map<tuple<int,int,int>, tuple<int,int,int>> parent;

bool valid(int ML,int CL){
    int MR=3-ML, CR=3-CL;
    if(ML<0||CL<0||ML>3||CL>3) return false;
    if(ML>0 && ML<CL) return false;
    if(MR>0 && MR<CR) return false;
    return true;
}

bool dfs(int ML,int CL,int B){
    auto cur=make_tuple(ML,CL,B);
    if(vis.count(cur)) return false;
    vis.insert(cur);

    if(cur==make_tuple(0,0,1)) return true;

    vector<pair<int,int>> moves={{1,0},{2,0},{0,1},{0,2},{1,1}};

    for(auto [m,c]:moves){
        int nML=ML, nCL=CL, nB;
        if(B==0){ nML-=m; nCL-=c; nB=1; }
        else { nML+=m; nCL+=c; nB=0; }

        if(valid(nML,nCL)){
            auto nxt=make_tuple(nML,nCL,nB);
            parent[nxt]=cur;
            if(dfs(nML,nCL,nB)) return true;
        }
    }
    return false;
}

void print(tuple<int,int,int> cur){
    vector<tuple<int,int,int>> path;
    while(parent.count(cur)){
        path.push_back(cur);
        cur=parent[cur];
    }
    path.push_back(make_tuple(3,3,0));
    reverse(path.begin(),path.end());

    for(auto [ml,cl,b]:path)
        cout<<"ML="<<ml<<" CL="<<cl<<" Boat="<<(b==0?"L":"R")<<"\n";
}

int main(){
    if(dfs(3,3,0)) print({0,0,1});
}