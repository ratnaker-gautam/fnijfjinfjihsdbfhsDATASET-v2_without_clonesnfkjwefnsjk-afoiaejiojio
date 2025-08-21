//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50

void initBoard(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2; // initialize the board with random 0s and 1s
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

int countNeighbors(int board[ROWS][COLS], int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i + j!= 0) && (x + i >= 0) && (x + i < COLS) && (y + j >= 0) && (y + j < ROWS)) {
                count += board[y + j][x + i];
            }
        }
    }
    return count;
}

void nextGeneration(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (board[i][j] == 1) {
                if (neighbors < 2) {
                    board[i][j] = 0;
                } else if (neighbors > 3) {
                    board[i][j] = 0;
                }
            } else if (board[i][j] == 0) {
                if (neighbors == 3) {
                    board[i][j] = 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int board[ROWS][COLS];
    initBoard(board);
    int generation = 0;
    while (1) {
        generation++;
        printBoard(board);
        nextGeneration(board);
        if (generation == 100) {
            break;
        }
    }
    return 0;
}