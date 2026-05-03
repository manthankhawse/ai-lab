#include <bits/stdc++.h>
using namespace std;

char board[3][3];

void initBoard() {
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            board[i][j] = ' ';
}

void printBoard() {
    cout << "\n";
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            cout << board[i][j];
            if(j<2) cout << " | ";
        }
        cout << "\n";
        if(i<2) cout << "--+---+--\n";
    }
    cout << "\n";
}

bool isMovesLeft() {
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(board[i][j]==' ')
                return true;
    return false;
}

int evaluate() {
    for(int i=0;i<3;i++){
        if(board[i][0]==board[i][1] && board[i][1]==board[i][2]){
            if(board[i][0]=='O') return +10;
            if(board[i][0]=='X') return -10;
        }
    }

    for(int i=0;i<3;i++){
        if(board[0][i]==board[1][i] && board[1][i]==board[2][i]){
            if(board[0][i]=='O') return +10;
            if(board[0][i]=='X') return -10;
        }
    }

    if(board[0][0]==board[1][1] && board[1][1]==board[2][2]){
        if(board[0][0]=='O') return +10;
        if(board[0][0]=='X') return -10;
    }

    if(board[0][2]==board[1][1] && board[1][1]==board[2][0]){
        if(board[0][2]=='O') return +10;
        if(board[0][2]=='X') return -10;
    }

    return 0;
}

int minimax(bool isMax) {
    int score = evaluate();

    if(score == 10) return score;
    if(score == -10) return score;
    if(!isMovesLeft()) return 0;

    if(isMax) {
        int best = -1000;
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(board[i][j]==' '){
                    board[i][j] = 'O';
                    best = max(best, minimax(false));
                    board[i][j] = ' ';
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(board[i][j]==' '){
                    board[i][j] = 'X';
                    best = min(best, minimax(true));
                    board[i][j] = ' ';
                }
            }
        }
        return best;
    }
}

pair<int,int> findBestMove() {
    int bestVal = -1000;
    pair<int,int> bestMove = {-1,-1};

    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(board[i][j]==' '){
                board[i][j] = 'O';
                int moveVal = minimax(false);
                board[i][j] = ' ';

                if(moveVal > bestVal){
                    bestMove = {i,j};
                    bestVal = moveVal;
                }
            }
        }
    }
    return bestMove;
}

// NON-AI MOVE
pair<int,int> nonAIMove() {
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(board[i][j]==' ')
                return {i,j};
        }
    }
    return {-1,-1};
}

int main() {
    initBoard();

    int choice;
    cout << "1. Non-AI\n2. AI (Minimax)\nChoose: ";
    cin >> choice;

    while(true){
        printBoard();

        int r,c;
        cout << "Enter row and col (0-2): ";
        cin >> r >> c;

        if(board[r][c] != ' ') continue;
        board[r][c] = 'X';

        if(evaluate() == -10){
            printBoard();
            cout << "You Win\n";
            break;
        }

        if(!isMovesLeft()){
            printBoard();
            cout << "Draw\n";
            break;
        }

        pair<int,int> move;

        if(choice == 1)
            move = nonAIMove();
        else
            move = findBestMove();

        board[move.first][move.second] = 'O';

        if(evaluate() == 10){
            printBoard();
            cout << "Computer Wins\n";
            break;
        }

        if(!isMovesLeft()){
            printBoard();
            cout << "Draw\n";
            break;
        }
    }
}