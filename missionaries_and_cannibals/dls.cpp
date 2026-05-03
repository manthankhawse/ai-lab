#include <bits/stdc++.h>
using namespace std;

set<tuple<int,int,int>> vis;

bool valid(int ML,int CL){
    int MR=3-ML, CR=3-CL;
    if(ML<0||CL<0||ML>3||CL>3) return false;
    if(ML>0 && ML<CL) return false;
    if(MR>0 && MR<CR) return false;
    return true;
}

bool dls(int ML,int CL,int B,int depth){
    if(depth<0) return false;

    if(ML==0 && CL==0 && B==1){
        cout<<"Goal Reached\n";
        return true;
    }

    auto cur=make_tuple(ML,CL,B);
    vis.insert(cur);

    vector<pair<int,int>> moves={{1,0},{2,0},{0,1},{0,2},{1,1}};

    for(auto [m,c]:moves){
        int nML=ML, nCL=CL, nB;
        if(B==0){ nML-=m; nCL-=c; nB=1; }
        else { nML+=m; nCL+=c; nB=0; }

        auto nxt=make_tuple(nML,nCL,nB);

        if(valid(nML,nCL) && !vis.count(nxt)){
            if(dls(nML,nCL,nB,depth-1)) return true;
        }
    }
    return false;
}

int main(){
    dls(3,3,0,3);
}