//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define ROWS 20
#define COLS 30
#define NEIGHBORS 8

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
            if (board[i][j]) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void countNeighbors(int x, int y, int count[NEIGHBORS]) {
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && x + i >= 0 && x + i < ROWS && y + j >= 0 && y + j < COLS) {
                count[(i + 1) * 3 + (j + 1)] = board[x + i][y + j];
            }
        }
    }
}

void nextGeneration() {
    int i, j;
    int count[NEIGHBORS];
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            countNeighbors(i, j, count);
            int liveNeighbors = 0;
            if (board[i][j]) {
                if (count[1] && count[2] && count[3]) {
                    liveNeighbors++;
                }
                if (count[4] && count[5] && count[6]) {
                    liveNeighbors++;
                }
                if (count[7] && count[8] && count[9]) {
                    liveNeighbors++;
                }
            } else {
                if (count[1] && count[2] && count[3]) {
                    liveNeighbors++;
                }
            }
            if (liveNeighbors == 3 || liveNeighbors == 2 && board[i][j]) {
                board[i][j] = 1;
            } else if (liveNeighbors < 2 || liveNeighbors == 2 &&!board[i][j]) {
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
        printBoard();
        nextGeneration();
        generation++;
        if (generation % 100 == 0) {
            printf("Generation %d\n", generation);
        }
    }
    return 0;
}