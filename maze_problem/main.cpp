#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> maze;

int dx[] = {1, -1, 0, 0};
int dy[] = {0, 0, 1, -1};

bool isValid(int x, int y, vector<vector<bool>> &vis) {
    return (x >= 0 && x < n && y >= 0 && y < m &&
            maze[x][y] == 0 && !vis[x][y]);
}

void printPath(map<pair<int,int>, pair<int,int>> &parent,
               pair<int,int> end) {
    vector<pair<int,int>> path;

    while(end != make_pair(-1,-1)) {
        path.push_back(end);
        end = parent[end];
    }

    reverse(path.begin(), path.end());

    cout << "Shortest Path:\n";
    for(auto &p : path)
        cout << "(" << p.first << ", " << p.second << ")\n";
}

void BFS(pair<int,int> start, pair<int,int> goal) {
    queue<pair<int,int>> q;
    vector<vector<bool>> vis(n, vector<bool>(m, false));
    map<pair<int,int>, pair<int,int>> parent;

    q.push(start);
    vis[start.first][start.second] = true;
    parent[start] = {-1,-1};

    while(!q.empty()) {
        auto [x,y] = q.front();
        q.pop();

        if(make_pair(x,y) == goal) {
            printPath(parent, goal);
            return;
        }

        for(int i=0;i<4;i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if(isValid(nx, ny, vis)) {
                vis[nx][ny] = true;
                parent[{nx,ny}] = {x,y};
                q.push({nx,ny});
            }
        }
    }

    cout << "No path exists\n";
}

int main() {
    maze = {
        {0, 1, 0, 0},
        {0, 0, 0, 1},
        {1, 0, 1, 0},
        {0, 0, 0, 0}
    };

    n = maze.size();
    m = maze[0].size();

    pair<int,int> start = {0,0};
    pair<int,int> goal = {3,3};

    BFS(start, goal);
}