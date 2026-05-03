#include <bits/stdc++.h>
using namespace std;

int n=4,m=4;
vector<vector<int>> maze={
    {0,1,0,0},
    {0,0,0,1},
    {1,0,1,0},
    {0,0,0,0}
};

bool vis[10][10];
int dx[]={1,-1,0,0}, dy[]={0,0,1,-1};

bool dls(int x,int y,int gx,int gy,int depth){
    if(depth<0) return false;
    if(x==gx && y==gy){
        cout<<"Reached Goal\n";
        return true;
    }

    vis[x][y]=true;

    for(int i=0;i<4;i++){
        int nx=x+dx[i], ny=y+dy[i];
        if(nx>=0&&ny>=0&&nx<n&&ny<m && maze[nx][ny]==0 && !vis[nx][ny]){
            if(dls(nx,ny,gx,gy,depth-1)) return true;
        }
    }
    return false;
}

int main(){
    dls(0,0,3,3,3);
}