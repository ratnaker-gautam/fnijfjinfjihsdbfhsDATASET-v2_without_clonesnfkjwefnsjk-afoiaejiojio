//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS];

void initBoard() {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            board[i][j] = DEAD;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; ++i) {
        for (j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue;
            if (board[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS] == ALIVE) {
                ++count;
            }
        }
    }
    return count;
}

void nextGeneration() {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    board[i][j] = DEAD;
                }
            } else {
                if (neighbors == 3) {
                    board[i][j] = ALIVE;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    printf("Initial board:\n");
    printBoard();
    int x = rand() % ROWS;
    int y = rand() % COLS;
    board[x][y] = ALIVE;
    int steps = 0;
    while (steps < 1000) {
        ++steps;
        nextGeneration();
        if (steps % 10 == 0) {
            printf("Board after %d steps:\n", steps);
            printBoard();
        }
    }
    return 0;
}