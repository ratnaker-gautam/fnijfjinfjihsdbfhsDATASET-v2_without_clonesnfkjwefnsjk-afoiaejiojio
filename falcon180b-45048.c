//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define MAX_ITERATIONS 100

char board[ROWS][COLS];

void initializeBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2 == 0? 0 : 1;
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

int countNeighbors(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            if ((x + i >= 0 && x + i < ROWS) && (y + j >= 0 && y + j < COLS)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

void nextGeneration() {
    int i, j;
    char tempBoard[ROWS][COLS];
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == 1) {
                if (neighbors < 2) {
                    tempBoard[i][j] = 0;
                } else if (neighbors > 3) {
                    tempBoard[i][j] = 0;
                } else {
                    tempBoard[i][j] = 1;
                }
            } else {
                if (neighbors == 3) {
                    tempBoard[i][j] = 1;
                } else {
                    tempBoard[i][j] = 0;
                }
            }
        }
    }
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = tempBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    initializeBoard();
    int iterations = 0;
    while (iterations < MAX_ITERATIONS) {
        printBoard();
        nextGeneration();
        iterations++;
        usleep(100000);
    }
    return 0;
}