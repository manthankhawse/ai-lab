#include <bits/stdc++.h>
using namespace std;

bool isSafe(vector<int> &state, int row, int col) {
    for(int i = 0; i < row; i++) {
        int c = state[i];

        if(c == col) return false; // same column
        if(abs(c - col) == abs(i - row)) return false; // diagonal
    }
    return true;
}

void printBoard(vector<int> &state) {
    cout << "Solution:\n";
    for(int i = 0; i < 8; i++) {
        for(int j = 0; j < 8; j++) {
            if(state[i] == j) cout << "Q ";
            else cout << ". ";
        }
        cout << "\n";
    }
    cout << "\n";
}

void BFS() {
    queue<vector<int>> q;
    q.push({}); // empty state

    while(!q.empty()) {
        vector<int> state = q.front();
        q.pop();

        int row = state.size();

        if(row == 8) {
            printBoard(state);
            return; // prints first solution
        }

        for(int col = 0; col < 8; col++) {
            if(isSafe(state, row, col)) {
                vector<int> next = state;
                next.push_back(col);
                q.push(next);
            }
        }
    }

    cout << "No solution\n";
}

int main() {
    BFS();
}