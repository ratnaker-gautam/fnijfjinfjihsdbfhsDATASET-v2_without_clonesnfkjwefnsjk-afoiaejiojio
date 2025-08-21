//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define DROPS 5000
#define THRESHOLD 3

int grid[ROWS][COLS];
int numDrops;
int connected[ROWS][COLS];

void initGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
            connected[i][j] = 0;
        }
    }
}

void displayGrid() {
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

int countConnected(int i, int j) {
    int count = 0;
    if (i > 0 && grid[i-1][j] == 1) count++;
    if (i < ROWS-1 && grid[i+1][j] == 1) count++;
    if (j > 0 && grid[i][j-1] == 1) count++;
    if (j < COLS-1 && grid[i][j+1] == 1) count++;
    return count;
}

int main() {
    srand(time(NULL));
    initGrid();
    for (int i = 0; i < DROPS; i++) {
        int r = rand() % ROWS;
        int c = rand() % COLS;
        if (grid[r][c] == 0) {
            grid[r][c] = 1;
            numDrops++;
        }
    }
    displayGrid();
    printf("Number of drops: %d\n", numDrops);
    return 0;
}