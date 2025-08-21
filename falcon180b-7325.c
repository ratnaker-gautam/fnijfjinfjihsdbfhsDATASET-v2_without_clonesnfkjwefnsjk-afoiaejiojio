//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10

void initBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void placePiece(char board[SIZE][SIZE], int piece, int x, int y) {
    board[x][y] = piece;
}

int checkWin(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == board[i][1] && board[i][1] == board[i][2]) ||
            (board[i][0] == board[i][2] && board[i][2] == board[i][1]) ||
            (board[i][1] == board[i][2] && board[i][2] == board[i][0])) {
            return 1;
        }
    }

    for (int j = 0; j < SIZE; j++) {
        if ((board[0][j] == board[1][j] && board[1][j] == board[2][j]) ||
            (board[0][j] == board[2][j] && board[2][j] == board[1][j]) ||
            (board[1][j] == board[2][j] && board[2][j] == board[0][j])) {
            return 1;
        }
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }

    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));
    char board[SIZE][SIZE];
    initBoard(board);
    int player = 1;
    int turn = 0;
    int win = 0;

    while (win == 0) {
        printBoard(board);
        int x, y;
        if (turn % 2 == 0) {
            printf("Player 1's turn.\n");
            scanf("%d%d", &x, &y);
            x--;
            y--;
            placePiece(board, 1, x, y);
            win = checkWin(board);
            if (win == 0) {
                turn++;
            }
        } else {
            printf("Player 2's turn.\n");
            scanf("%d%d", &x, &y);
            x--;
            y--;
            placePiece(board, 2, x, y);
            win = checkWin(board);
            if (win == 0) {
                turn++;
            }
        }
    }

    printf("Player %d wins!\n", player);

    return 0;
}