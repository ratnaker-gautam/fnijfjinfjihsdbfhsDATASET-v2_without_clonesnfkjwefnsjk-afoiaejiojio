//Falcon-180B DATASET v1.0 Category: Tic Tac Toe AI ; Style: active
#include <stdio.h>
#include <stdlib.h>

char board[3][3] = {{'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}};
char currentPlayer = 'X';

void printBoard() {
    printf("\n");
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin() {
    for(int i = 0; i < 3; i++) {
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
        if(board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }
    if(board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }
    if(board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }
    return 0;
}

int checkTie() {
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            if(board[i][j]!= 'X' && board[i][j]!= 'O') {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    int player = rand() % 2;
    if(player == 0) {
        currentPlayer = 'O';
    }
    int moves = 0;
    while(moves < 9) {
        int row, col;
        do {
            row = rand() % 3;
            col = rand() % 3;
        } while(board[row][col]!= '1' && board[row][col]!= '2' && board[row][col]!= '3' && board[row][col]!= '4' && board[row][col]!= '5' && board[row][col]!= '6' && board[row][col]!= '7' && board[row][col]!= '8' && board[row][col]!= '9');
        board[row][col] = (char)(moves + '0');
        moves++;
        printBoard();
        if(checkWin()) {
            printf("\nPlayer %c wins!\n", currentPlayer);
            break;
        } else if(checkTie()) {
            printf("\nTie game!\n");
            break;
        }
        currentPlayer = (currentPlayer == 'X')? 'O' : 'X';
    }
    return 0;
}