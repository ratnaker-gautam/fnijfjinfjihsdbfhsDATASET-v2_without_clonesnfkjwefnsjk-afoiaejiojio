//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 3

int grid[ROWS][COLS];
int drops = 0;

void initGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void printGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int countAdjDrops(int row, int col) {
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

int main() {
    srand(time(NULL));
    initGrid();

    for (int i = 0; i < DROPS; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (grid[row][col] == 0) {
            grid[row][col] = 1;
            drops++;
        }
    }

    printGrid();

    while (drops > 0) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (grid[row][col] == 1) {
            int adjCount = countAdjDrops(row, col);
            if (adjCount == 0 || adjCount == 1 && rand() % 2 == 1) {
                grid[row][col] = 0;
                drops--;
            }
        }
    }

    printGrid();

    return 0;
}