//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000

int grid[ROWS][COLS]; // the grid
int numDrops; // number of drops

void init() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
    numDrops = 0;
}

void drop() {
    int x = rand() % ROWS;
    int y = rand() % COLS;
    if (grid[x][y] == 0) {
        grid[x][y] = 1;
        numDrops++;
    }
}

void percolate() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1 && i > 0 && grid[i-1][j] == 0) {
                grid[i][j] = 0;
                grid[i-1][j] = 1;
            } else if (grid[i][j] == 1 && j > 0 && grid[i][j-1] == 0) {
                grid[i][j] = 0;
                grid[i][j-1] = 1;
            }
        }
    }
}

void printGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    init();
    for (int i = 0; i < DROPS; i++) {
        drop();
    }
    percolate();
    printGrid();
    printf("Number of drops: %d\n", numDrops);
    return 0;
}