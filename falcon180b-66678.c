//Falcon-180B DATASET v1.0 Category: Table Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void printBoard(int board[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void initBoard(int board[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

int checkWin(int board[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        if(board[i][0] == 1 && board[i][1] == 1 && board[i][2] == 1) {
            return 1;
        }
        if(board[0][i] == 1 && board[1][i] == 1 && board[2][i] == 1) {
            return 1;
        }
    }
    if(board[0][0] == 1 && board[1][1] == 1 && board[2][2] == 1) {
        return 1;
    }
    if(board[0][2] == 1 && board[1][1] == 1 && board[2][0] == 1) {
        return 1;
    }
    return 0;
}

void playGame(int board[SIZE][SIZE]) {
    int player = 1;
    while(player == 1 || player == 2) {
        printBoard(board);
        int x, y;
        if(player == 1) {
            printf("Player 1's turn. Enter your move: ");
            scanf("%d %d", &x, &y);
            if(board[x][y]!= 0) {
                printf("Invalid move. Try again.\n");
                continue;
            }
            board[x][y] = 1;
            if(checkWin(board)) {
                printf("Player 1 wins!\n");
                player = 0;
            } else if(checkTie(board)) {
                printf("Tie game.\n");
                player = 0;
            } else {
                player = 2;
            }
        } else {
            printf("Player 2's turn. Enter your move: ");
            scanf("%d %d", &x, &y);
            if(board[x][y]!= 0) {
                printf("Invalid move. Try again.\n");
                continue;
            }
            board[x][y] = 2;
            if(checkWin(board)) {
                printf("Player 2 wins!\n");
                player = 0;
            } else if(checkTie(board)) {
                printf("Tie game.\n");
                player = 0;
            } else {
                player = 1;
            }
        }
    }
}

int checkTie(int board[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if(board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(0));
    int board[SIZE][SIZE];
    initBoard(board);
    playGame(board);
    return 0;
}