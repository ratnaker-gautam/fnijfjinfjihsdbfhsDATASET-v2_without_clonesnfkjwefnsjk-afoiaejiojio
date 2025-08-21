//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 25
#define COLS 80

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
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    if (x > 0 && board[x - 1][y]) count++;
    if (x < ROWS - 1 && board[x + 1][y]) count++;
    if (y > 0 && board[x][y - 1]) count++;
    if (y < COLS - 1 && board[x][y + 1]) count++;
    if (x > 0 && y > 0 && board[x - 1][y - 1]) count++;
    if (x < ROWS - 1 && y > 0 && board[x + 1][y - 1]) count++;
    if (x > 0 && y < COLS - 1 && board[x - 1][y + 1]) count++;
    if (x < ROWS - 1 && y < COLS - 1 && board[x + 1][y + 1]) count++;
    return count;
}

void nextGeneration() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    int generations = 0;
    while (1) {
        printBoard();
        nextGeneration();
        generations++;
        if (generations == 100) break;
    }
    return 0;
}