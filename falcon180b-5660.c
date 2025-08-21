//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define MAX_DROPS 1000
#define BOUNDARY 1
#define FULL 2
#define DROP 3

int grid[ROWS][COLS];
int drops = 0;

void initGrid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = BOUNDARY;
        }
    }
}

void printGrid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void percolate() {
    int i, j, k;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == BOUNDARY && drops < MAX_DROPS) {
                grid[i][j] = DROP;
                drops++;
            }
        }
    }
}

void updateGrid() {
    int i, j, k;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == DROP) {
                if (i > 0 && grid[i-1][j] == FULL) {
                    grid[i][j] = FULL;
                    grid[i-1][j] = BOUNDARY;
                } else if (i < ROWS-1 && grid[i+1][j] == FULL) {
                    grid[i][j] = FULL;
                    grid[i+1][j] = BOUNDARY;
                } else if (j > 0 && grid[i][j-1] == FULL) {
                    grid[i][j] = FULL;
                    grid[i][j-1] = BOUNDARY;
                } else if (j < COLS-1 && grid[i][j+1] == FULL) {
                    grid[i][j] = FULL;
                    grid[i][j+1] = BOUNDARY;
                }
            }
        }
    }
}

void main() {
    srand(time(NULL));
    initGrid();
    percolate();
    printGrid();
    while (drops < MAX_DROPS) {
        updateGrid();
        printGrid();
    }
    printf("Percolation complete.\n");
}