//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000

int grid[ROWS][COLS];
int numDrops;

void initGrid() {
    srand(time(NULL));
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

void percolate() {
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            if (x > 0 && grid[x-1][y] == 1) {
                grid[x-1][y] = 2;
            }
            if (x < ROWS-1 && grid[x+1][y] == 1) {
                grid[x+1][y] = 2;
            }
            if (y > 0 && grid[x][y-1] == 1) {
                grid[x][y-1] = 2;
            }
            if (y < COLS-1 && grid[x][y+1] == 1) {
                grid[x][y+1] = 2;
            }
        }
    }
}

int main() {
    initGrid();
    percolate();
    printGrid();
    return 0;
}