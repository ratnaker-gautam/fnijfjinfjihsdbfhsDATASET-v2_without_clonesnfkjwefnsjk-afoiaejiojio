//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 20
#define ROWS 10
#define COLS 20

int board[ROWS][COLS];

void initBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void nextGeneration() {
    int i, j, count = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            if (board[i][j] == 1) {
                if (i > 0 && board[i - 1][j] == 1) count++;
                if (i < ROWS - 1 && board[i + 1][j] == 1) count++;
                if (j > 0 && board[i][j - 1] == 1) count++;
                if (j < COLS - 1 && board[i][j + 1] == 1) count++;
            }
            if (count == 3 || count == 2 && board[i][j] == 1)
                board[i][j] = 1;
            else
                board[i][j] = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    int i;
    for (i = 0; i < 10; i++) {
        printBoard();
        nextGeneration();
    }
    return 0;
}