//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define ROWS 20
#define COLS 30

int board[ROWS][COLS];

void initBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void nextGeneration() {
    int newBoard[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int count = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((k == 0 && l == 0) || (k == 0 && l == 1) || (k == 0 && l == -1) || (k == 1 && l == 0) || (k == -1 && l == 0)) {
                        count += board[(i + k) % ROWS][(j + l) % COLS];
                    }
                }
            }
            if (board[i][j] == 1 && count < 2) {
                newBoard[i][j] = 0;
            }
            else if (board[i][j] == 0 && count == 3) {
                newBoard[i][j] = 1;
            }
            else {
                newBoard[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    initBoard();
    printBoard();
    while (1) {
        nextGeneration();
        printBoard();
    }
    return 0;
}