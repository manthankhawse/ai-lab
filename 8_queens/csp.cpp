#include <bits/stdc++.h>
using namespace std;

int n = 8;
vector<int> board(8, -1);

bool isSafe(int row, int col) {
    for(int i = 0; i < row; i++) {
        if(board[i] == col) return false;
        if(abs(board[i] - col) == abs(i - row)) return false;
    }
    return true;
}

bool solve(int row) {
    if(row == n) return true;

    for(int col = 0; col < n; col++) {
        if(isSafe(row, col)) {
            board[row] = col;

            if(solve(row + 1)) return true;

            board[row] = -1; // backtrack
        }
    }
    return false;
}

void printBoard() {
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(board[i] == j) cout << "Q ";
            else cout << ". ";
        }
        cout << "\n";
    }
}

int main() {
    if(solve(0)) {
        cout << "Solution:\n";
        printBoard();
    } else {
        cout << "No solution\n";
    }
}