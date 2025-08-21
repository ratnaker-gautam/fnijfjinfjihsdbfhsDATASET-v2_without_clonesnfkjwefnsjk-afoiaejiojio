//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20 // size of the grid
#define DROPS 100 // number of drops to simulate
#define PROB 0.5 // probability of a site being open

int grid[SIZE][SIZE] = {0}; // initialize the grid with 0s

void init() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        grid[i][0] = 1; // top row is always open
        grid[i][SIZE-1] = 1; // bottom row is always open
    }
    for (j = 0; j < SIZE; j++) {
        grid[0][j] = 1; // left column is always open
        grid[SIZE-1][j] = 1; // right column is always open
    }
}

void percolate() {
    int i, j, k;
    for (k = 0; k < DROPS; k++) {
        i = rand() % SIZE; // random row
        j = rand() % SIZE; // random column
        if (grid[i][j] == 0 && rand() % 100 < PROB*100) { // open with probability PROB
            grid[i][j] = 1;
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator
    init();
    percolate();
    print_grid();
    return 0;
}