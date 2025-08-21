//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

void initBoard(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void countNeighbors(int board[ROWS][COLS], int row, int col, int neighbors) {
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && ((row + i) >= 0 && (row + i) < ROWS && (col + j) >= 0 && (col + j) < COLS)) {
                neighbors += board[row + i][col + j];
            }
        }
    }
}

void nextGeneration(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = 0;
            countNeighbors(board, i, j, neighbors);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    int board[ROWS][COLS];
    initBoard(board);
    int generation = 0;
    while (1) {
        printBoard(board);
        nextGeneration(board);
        generation++;
        if (generation == 100) {
            break;
        }
    }
    return 0;
}