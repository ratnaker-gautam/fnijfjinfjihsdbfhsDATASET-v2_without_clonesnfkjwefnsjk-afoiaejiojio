//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: automated
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define ROWS 20
#define COLS 60

int board[ROWS][COLS];
int nextBoard[ROWS][COLS];
int count = 0;
int x, y;

void initBoard() {
    srand(time(0));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("\033[1;31m");
            } else {
                printf("\033[1;32m");
            }
            printf("*");
            printf("\033[0m");
        }
        printf("\n");
    }
}

void nextGeneration() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = 0;
            if (i > 0 && board[i - 1][j] == 1) {
                neighbors++;
            }
            if (i < ROWS - 1 && board[i + 1][j] == 1) {
                neighbors++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                neighbors++;
            }
            if (j < COLS - 1 && board[i][j + 1] == 1) {
                neighbors++;
            }
            if (neighbors == 3 || neighbors == 2 && board[i][j] == 1) {
                nextBoard[i][j] = 1;
            } else {
                nextBoard[i][j] = 0;
            }
        }
    }
}

int main() {
    initBoard();
    while (1) {
        printBoard();
        nextGeneration();
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                board[i][j] = nextBoard[i][j];
            }
        }
        count++;
        if (count == 10) {
            break;
        }
    }
    return 0;
}