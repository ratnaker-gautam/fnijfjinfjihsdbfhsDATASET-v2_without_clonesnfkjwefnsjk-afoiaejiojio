//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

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
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    int i, j;
    int count = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int aliveNeighbours = 0;
            if (i > 0 && board[i - 1][j] == 1) {
                aliveNeighbours++;
            }
            if (i < ROWS - 1 && board[i + 1][j] == 1) {
                aliveNeighbours++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                aliveNeighbours++;
            }
            if (j < COLS - 1 && board[i][j + 1] == 1) {
                aliveNeighbours++;
            }
            if (aliveNeighbours == 3 || aliveNeighbours == 2 && board[i][j] == 1) {
                board[i][j] = 1;
            } else {
                board[i][j] = 0;
            }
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
        printf("Generation %d\n", generation);
        nextGeneration();
        generation++;
        usleep(100000);
    }
    return 0;
}