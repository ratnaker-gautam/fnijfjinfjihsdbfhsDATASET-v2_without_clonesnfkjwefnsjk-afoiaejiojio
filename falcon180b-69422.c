//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 500 // maximum size of the grid
#define DROPS 10000 // number of drops to simulate
#define PROBABILITY 0.5 // probability of a site being open

// function to initialize the grid with all sites closed
void init_grid(int grid[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = 0; // closed site
        }
    }
}

// function to simulate a single drop
void simulate_drop(int grid[MAX_SIZE][MAX_SIZE], int x, int y) {
    int dx = 0, dy = -1; // initial direction of flow
    while (grid[x][y] == 0 && y >= 0) {
        grid[x][y] = 1; // open site
        y--;
        if (dx == 0) {
            dx = -1;
        } else if (dx == -1) {
            dx = 0;
        }
    }
    if (dx == -1) {
        simulate_drop(grid, x, y + 1);
    } else {
        simulate_drop(grid, x + 1, y);
    }
}

// function to simulate DROPS drops and return the number of open sites
int simulate_percolation(int grid[MAX_SIZE][MAX_SIZE]) {
    int i, j, open_sites = 0;
    srand(time(NULL)); // seed the random number generator
    for (i = 0; i < DROPS; i++) {
        int x = rand() % MAX_SIZE; // random x coordinate
        int y = rand() % MAX_SIZE; // random y coordinate
        while (grid[x][y]!= 0) { // keep trying until an open site is found
            x = rand() % MAX_SIZE; // random x coordinate
            y = rand() % MAX_SIZE; // random y coordinate
        }
        simulate_drop(grid, x, y); // simulate a drop at the open site
        open_sites++; // increment the number of open sites
    }
    return open_sites;
}

int main() {
    int grid[MAX_SIZE][MAX_SIZE];
    init_grid(grid); // initialize the grid with all sites closed
    int open_sites = simulate_percolation(grid); // simulate DROPS drops and count the number of open sites
    printf("Number of open sites: %d\n", open_sites);
    return 0;
}