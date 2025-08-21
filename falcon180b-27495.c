//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 0.5

int grid[ROWS][COLS] = {0};
int topRow = -1;
int bottomRow = -1;
int numDrops = 0;
double porosity = 0.8;

void initGrid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    topRow = 0;
    bottomRow = ROWS - 1;
}

void percolate() {
    int row = topRow;
    while (row <= bottomRow) {
        int col = rand() % COLS;
        if (grid[row][col] == 0) {
            grid[row][col] = 1;
            if (row == topRow) {
                topRow++;
            }
        }
        row++;
    }
}

int checkPercolation() {
    int row = topRow;
    while (row <= bottomRow) {
        int col = rand() % COLS;
        if (grid[row][col] == 0) {
            return 0;
        }
        row++;
    }
    return 1;
}

int main() {
    initGrid();
    for (int i = 0; i < DROPS; i++) {
        percolate();
        numDrops++;
        if (checkPercolation()) {
            printf("Percolation occurred at drop %d\n", numDrops);
            return 0;
        }
    }
    printf("No percolation after %d drops\n", numDrops);
    return 0;
}