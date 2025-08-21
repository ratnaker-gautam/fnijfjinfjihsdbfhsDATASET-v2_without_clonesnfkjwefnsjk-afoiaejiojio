//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20 // number of rows and columns
#define DROP_RATE 0.5 // probability of a site being wet
#define NUM_DROPS 1000 // number of water drops

int grid[SIZE][SIZE]; // the grid of sites

void init() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0; // initially all sites are dry
        }
    }
}

void percolate() {
    int i, j, k, count = 0;
    while (count < NUM_DROPS) {
        i = rand() % SIZE; // random row
        j = rand() % SIZE; // random column
        if (grid[i][j] == 0 && rand() % 100 < DROP_RATE * 100) { // drop of water
            grid[i][j] = 1; // mark site as wet
            count++;
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init();
    percolate();
    print_grid();
    return 0;
}