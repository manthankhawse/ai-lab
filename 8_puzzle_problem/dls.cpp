#include <bits/stdc++.h>
using namespace std;

string goal="123456780";
set<string> vis;

vector<string> moves(string s){
    vector<string> res;
    int i=s.find('0'), x=i/3,y=i%3;
    int dx[]={1,-1,0,0}, dy[]={0,0,1,-1};

    for(int k=0;k<4;k++){
        int nx=x+dx[k], ny=y+dy[k];
        if(nx>=0&&nx<3&&ny>=0&&ny<3){
            string t=s;
            swap(t[x*3+y],t[nx*3+ny]);
            res.push_back(t);
        }
    }
    return res;
}

bool dls(string cur,int depth){
    if(depth<0) return false;
    if(cur==goal){
        cout<<"Goal Found\n";
        return true;
    }

    vis.insert(cur);

    for(auto nxt:moves(cur)){
        if(!vis.count(nxt) && dls(nxt,depth-1))
            return true;
    }
    return false;
}

int main(){
    string start="123405678";
    dls(start,3);
}