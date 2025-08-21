//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500
#define THRESHOLD 3

int grid[ROWS][COLS] = {0};
int numDrops = 0;

void initGrid() {
    srand(time(0));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void drawGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int countAdjacentDrops(int row, int col) {
    int count = 0;
    if (row > 0 && grid[row - 1][col] == 1) {
        count++;
    }
    if (col > 0 && grid[row][col - 1] == 1) {
        count++;
    }
    if (row < ROWS - 1 && grid[row + 1][col] == 1) {
        count++;
    }
    if (col < COLS - 1 && grid[row][col + 1] == 1) {
        count++;
    }
    return count;
}

void percolate(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }
    if (grid[row][col] == 1 && numDrops < DROPS) {
        grid[row][col] = 2;
        numDrops++;
    }
}

int main() {
    initGrid();
    drawGrid();
    int row, col;
    while (numDrops < DROPS) {
        row = rand() % ROWS;
        col = rand() % COLS;
        if (grid[row][col] == 0 && countAdjacentDrops(row, col) == THRESHOLD) {
            percolate(row, col);
        }
    }
    printf("\nPercolation complete!\n");
    drawGrid();
    return 0;
}