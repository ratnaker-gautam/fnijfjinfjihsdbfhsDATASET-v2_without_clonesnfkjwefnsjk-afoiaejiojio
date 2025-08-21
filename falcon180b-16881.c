//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 200
#define THRESHOLD 3

int grid[ROWS][COLS];
int numDrops;

void initGrid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void printGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int countAdjDrops(int r, int c) {
    int count = 0;
    if (r > 0 && grid[r-1][c]) count++;
    if (c > 0 && grid[r][c-1]) count++;
    if (r < ROWS-1 && grid[r+1][c]) count++;
    if (c < COLS-1 && grid[r][c+1]) count++;
    return count;
}

void percolate(int r, int c) {
    grid[r][c] = 1;
    numDrops++;
    if (r > 0 && grid[r-1][c] == 1) {
        percolate(r-1, c);
    }
    if (c > 0 && grid[r][c-1] == 1) {
        percolate(r, c-1);
    }
    if (r < ROWS-1 && grid[r+1][c] == 1) {
        percolate(r+1, c);
    }
    if (c < COLS-1 && grid[r][c+1] == 1) {
        percolate(r, c+1);
    }
}

int main() {
    initGrid();
    printGrid();
    for (int i = 0; i < DROPS; i++) {
        int r = rand() % ROWS;
        int c = rand() % COLS;
        if (grid[r][c] == 0 && countAdjDrops(r, c) >= THRESHOLD) {
            percolate(r, c);
        }
    }
    printGrid();
    printf("Total drops: %d\n", numDrops);
    return 0;
}