#include <bits/stdc++.h>
using namespace std;

struct State {
    int x, y;
};

void printPath(map<pair<int,int>, pair<int,int>> parent, pair<int,int> goal) {
    vector<pair<int,int>> path;

    while(parent[goal] != make_pair(-1,-1)) {
        path.push_back(goal);
        goal = parent[goal];
    }
    path.push_back({0,0});

    reverse(path.begin(), path.end());

    cout << "Solution Path:\n";
    for(auto &p : path) {
        cout << "(" << p.first << ", " << p.second << ")\n";
    }
}

void BFS(int jug1, int jug2, int target) {
    queue<pair<int,int>> q;
    set<pair<int,int>> visited;
    map<pair<int,int>, pair<int,int>> parent;

    q.push({0,0});
    visited.insert({0,0});
    parent[{0,0}] = {-1,-1};

    while(!q.empty()) {
        auto [x,y] = q.front();
        q.pop();

        if(x == target || y == target) {
            printPath(parent, {x,y});
            return;
        }

        vector<pair<int,int>> nextStates;

        // Fill Jug1
        nextStates.push_back({jug1, y});

        // Fill Jug2
        nextStates.push_back({x, jug2});

        // Empty Jug1
        nextStates.push_back({0, y});

        // Empty Jug2
        nextStates.push_back({x, 0});

        // Pour Jug1 -> Jug2
        int pour = min(x, jug2 - y);
        nextStates.push_back({x - pour, y + pour});

        // Pour Jug2 -> Jug1
        pour = min(y, jug1 - x);
        nextStates.push_back({x + pour, y - pour});

        for(auto &state : nextStates) {
            if(!visited.count(state)) {
                visited.insert(state);
                parent[state] = {x,y};
                q.push(state);
            }
        }
    }

    cout << "No solution\n";
}

int main() {
    int jug1 = 4, jug2 = 3, target = 2;
    BFS(jug1, jug2, target);
}