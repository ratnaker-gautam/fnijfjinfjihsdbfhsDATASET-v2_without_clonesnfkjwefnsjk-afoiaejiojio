//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50

int board[ROWS][COLS];

void initBoard() {
    srand(time(NULL));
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
            int aliveNeighbors = 0;
            if (i > 0 && board[i - 1][j] == 1) {
                aliveNeighbors++;
            }
            if (i < ROWS - 1 && board[i + 1][j] == 1) {
                aliveNeighbors++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                aliveNeighbors++;
            }
            if (j < COLS - 1 && board[i][j + 1] == 1) {
                aliveNeighbors++;
            }
            if (aliveNeighbors == 3 || aliveNeighbors == 2 && board[i][j] == 1) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = 0;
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
    for (int i = 0; i < 100; i++) {
        nextGeneration();
        printBoard();
        printf("\n");
        sleep(1);
    }
    return 0;
}