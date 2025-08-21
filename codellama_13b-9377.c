//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: complex
/*
 * Percolation Simulator Example Program
 *
 * This program simulates the percolation process on a square grid.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // number of rows and columns in the grid

// function to initialize the grid
void init_grid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }
}

// function to check if the grid is percolated
int is_percolated(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        if (grid[i][0] == 1) {
            return 1;
        }
    }
    return 0;
}

// function to open a random site in the grid
void open_site(int grid[N][N]) {
    int i = rand() % N;
    int j = rand() % N;
    grid[i][j] = 1;
}

// function to simulate the percolation process
void simulate(int grid[N][N]) {
    int iter = 0;
    while (!is_percolated(grid)) {
        open_site(grid);
        iter++;
    }
    printf("Percolation occurred after %d iterations\n", iter);
}

int main() {
    srand(time(NULL));
    int grid[N][N];
    init_grid(grid);
    simulate(grid);
    return 0;
}