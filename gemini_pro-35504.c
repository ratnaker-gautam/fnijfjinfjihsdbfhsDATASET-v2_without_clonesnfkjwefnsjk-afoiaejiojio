//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid size
#define N 50

// Probability of a site being open
#define P 0.5

// Number of Monte Carlo simulations
#define M 100000

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Initialize grid
    int grid[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = (rand() < P * RAND_MAX);
        }
    }

    // Perform Monte Carlo simulations
    int count = 0;
    for (int i = 0; i < M; i++) {
        // Reset grid
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                grid[i][j] = (rand() < P * RAND_MAX);
            }
        }

        // Check for percolation
        int percolates = 0;
        for (int i = 0; i < N; i++) {
            if (grid[i][0] == 1) {
                percolates = 1;
                break;
            }
        }
        for (int i = N - 1; i >= 0; i--) {
            if (grid[i][N - 1] == 1) {
                percolates = 1;
                break;
            }
        }
        if (percolates) {
            count++;
        }
    }

    // Print results
    printf("Probability of percolation: %f\n", (double)count / M);

    return 0;
}