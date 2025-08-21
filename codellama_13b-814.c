//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: automated
/*
 * Percolation Simulator Example
 *
 * This program simulates the percolation of water through a porous medium,
 * such as soil or a filter. It models the flow of water through the medium
 * and calculates the probability of water percolating through the entire
 * medium.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000 // Number of grid points
#define L 1000 // Grid size
#define D 0.1 // Grid spacing
#define T 100 // Time steps

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Initialize grid
    double grid[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }

    // Add water to random grid points
    for (int i = 0; i < T; i++) {
        int x = rand() % N;
        int y = rand() % N;
        grid[x][y] = 1;
    }

    // Calculate percolation probability
    int percolated = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                percolated++;
            }
        }
    }
    double probability = (double) percolated / (N * N);

    // Print results
    printf("Percolation probability: %f\n", probability);

    return 0;
}