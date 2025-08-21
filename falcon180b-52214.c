//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 100
#define THRESHOLD 0.5

int grid[ROWS][COLS];
int numDrops;
double porosity;

void initGrid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = (rand() % 2)? 1 : 0;
        }
    }
    porosity = ((double)countBlocks(grid)) / (ROWS * COLS);
}

int countBlocks(int grid[ROWS][COLS]) {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    return count;
}

void percolate(int x, int y) {
    if (x < 0 || x >= ROWS || y < 0 || y >= COLS) {
        return;
    }
    if (grid[x][y] == 1) {
        grid[x][y] = 2;
        numDrops++;
    }
}

void addDrop(int x, int y) {
    if (grid[x][y] == 0) {
        grid[x][y] = 1;
        numDrops++;
    }
}

int main() {
    initGrid();
    printf("Porosity: %.2f\n", porosity);
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;
        addDrop(x, y);
        if (numDrops == DROPS) {
            break;
        }
    }
    printf("Dropped %d drops\n", numDrops);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 0) {
                percolate(i, j);
            }
        }
    }
    printf("Percolated %d drops\n", numDrops - countBlocks(grid));
    return 0;
}