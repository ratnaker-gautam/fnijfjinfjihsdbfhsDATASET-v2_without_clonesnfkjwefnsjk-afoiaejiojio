//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define NEIGHBORS 8

int board[ROWS][COLS];
int nextBoard[ROWS][COLS];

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

int countNeighbors(int x, int y) {
    int count = 0;
    int i, j;

    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < COLS) && (y + j >= 0 && y + j < ROWS)) {
                count += board[y + i][x + j];
            }
        }
    }

    return count;
}

void nextGeneration() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = countNeighbors(i, j);

            if (board[i][j] == 1) {
                if (neighbors < 2) {
                    nextBoard[i][j] = 0;
                } else if (neighbors > 3) {
                    nextBoard[i][j] = 0;
                } else {
                    nextBoard[i][j] = 1;
                }
            } else {
                if (neighbors == 3) {
                    nextBoard[i][j] = 1;
                } else {
                    nextBoard[i][j] = 0;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();

    int generation = 0;

    while (1) {
        printBoard();
        printf("Generation: %d\n", generation++);
        nextGeneration();
        system("clear");
        usleep(100000);
    }

    return 0;
}