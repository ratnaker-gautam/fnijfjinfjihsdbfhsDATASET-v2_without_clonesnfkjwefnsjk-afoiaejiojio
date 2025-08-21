//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: surrealist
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

void nextGeneration(int board[ROWS][COLS]) {
    int i, j, k, count;
    int newBoard[ROWS][COLS];

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            for (k = -1; k <= 1; k++) {
                if ((i + k >= 0) && (i + k < ROWS)) {
                    count += board[(i + k)][j];
                }
            }
            for (k = -1; k <= 1; k++) {
                if ((j + k >= 0) && (j + k < COLS)) {
                    count += board[i][(j + k)];
                }
            }
            count -= board[i][j];
            if (count == 3) {
                newBoard[i][j] = 1;
            } else if (count == 2) {
                newBoard[i][j] = board[i][j];
            } else {
                newBoard[i][j] = 0;
            }
        }
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    int board[ROWS][COLS];
    int i, j;

    srand(time(NULL));
    initBoard(board);

    while (1) {
        printBoard(board);
        nextGeneration(board);
        usleep(100000);
    }

    return 0;
}