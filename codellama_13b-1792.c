//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: ultraprecise
/*
 * percolation_simulator.c
 *
 * A simple percolation simulator program in C.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define P 0.5

int main() {
    srand(time(NULL));

    // Initialize the grid with random values
    int grid[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Perform the percolation simulation
    int num_percolated = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                // Check if the site is percolated
                if (is_percolated(grid, i, j)) {
                    num_percolated++;
                }
            }
        }
    }

    // Print the result
    printf("Number of percolated sites: %d\n", num_percolated);

    return 0;
}

// Check if the site is percolated
int is_percolated(int grid[N][N], int i, int j) {
    // Check if the site is in the boundaries of the grid
    if (i < 0 || i >= N || j < 0 || j >= N) {
        return 0;
    }

    // Check if the site is already percolated
    if (grid[i][j] == 1) {
        return 1;
    }

    // Check if the site is connected to an already percolated site
    if (grid[i][j-1] == 1 || grid[i][j+1] == 1 || grid[i-1][j] == 1 || grid[i+1][j] == 1) {
        return 1;
    }

    return 0;
}