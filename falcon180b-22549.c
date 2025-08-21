//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 50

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
            if (board[i][j] == 0) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

int countNeighbors(int board[ROWS][COLS], int x, int y) {
    int neighbors = 0;
    int i, j;

    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }

            int row = x + i;
            int col = y + j;

            if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
                neighbors += board[row][col];
            }
        }
    }

    return neighbors;
}

void nextGeneration(int board[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = countNeighbors(board, i, j);

            if (board[i][j] == 0) {
                if (neighbors == 3) {
                    board[i][j] = 1;
                }
            } else {
                if (neighbors < 2 || neighbors > 3) {
                    board[i][j] = 0;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int board[ROWS][COLS];

    initBoard(board);

    while (1) {
        printBoard(board);
        nextGeneration(board);
    }

    return 0;
}