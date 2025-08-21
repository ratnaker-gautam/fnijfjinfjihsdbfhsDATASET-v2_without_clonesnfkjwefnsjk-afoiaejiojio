//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 20
#define COLS 30
#define DROPS 500
#define THRESHOLD 0.5

int grid[ROWS][COLS];
int numDrops;
double porosity;

void initGrid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    porosity = (double)countEmptyCells() / (ROWS * COLS);
}

int countEmptyCells() {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 0) {
                count++;
            }
        }
    }
    return count;
}

void percolate() {
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            if (checkForPercolation(x, y)) {
                printf("Percolation occurred at drop %d\n", i + 1);
                return;
            }
        }
    }
    printf("No percolation after %d drops\n", DROPS);
}

int checkForPercolation(int x, int y) {
    if (x < 0 || y < 0 || x >= ROWS || y >= COLS) {
        return 0;
    }
    if (grid[x][y] == 1) {
        return 1;
    }
    grid[x][y] = 1;
    if (checkForPercolation(x - 1, y) || checkForPercolation(x + 1, y) ||
        checkForPercolation(x, y - 1) || checkForPercolation(x, y + 1)) {
        return 1;
    }
    grid[x][y] = 0;
    return 0;
}

int main() {
    initGrid();
    percolate();
    return 0;
}