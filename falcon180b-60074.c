//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20 // size of the grid
#define DROP_RATE 0.5 // probability of a site being wet
#define NUM_DROPS 1000 // number of water drops

int grid[SIZE][SIZE]; // the grid of sites
int num_wet_sites; // number of wet sites

void init_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0; // initially all sites are dry
        }
    }
}

void add_water_drop() {
    int i, j;
    srand(time(NULL)); // seed the random number generator with the current time
    i = rand() % SIZE; // choose a random row
    j = rand() % SIZE; // choose a random column
    if (grid[i][j] == 0 && rand() % 100 < DROP_RATE * 100) { // if the site is dry and a water drop falls on it
        grid[i][j] = 1; // mark the site as wet
        num_wet_sites++;
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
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
    int i;
    init_grid();
    for (i = 0; i < NUM_DROPS; i++) {
        add_water_drop();
    }
    printf("Number of wet sites: %d\n", num_wet_sites);
    print_grid();
    return 0;
}