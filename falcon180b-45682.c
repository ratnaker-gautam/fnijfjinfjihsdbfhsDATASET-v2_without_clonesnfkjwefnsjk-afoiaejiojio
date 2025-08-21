//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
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
            if (aliveNeighbors == 3) {
                newBoard[i][j] = 1;
            } else if (aliveNeighbors == 2) {
                newBoard[i][j] = board[i][j];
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
    srand(time(NULL));
    initBoard();
    int generation = 0;

    while (1) {
        system("clear");
        printBoard();
        printf("\nGeneration: %d\n", generation);
        nextGeneration();
        generation++;
        usleep(100000);
    }

    return 0;
}