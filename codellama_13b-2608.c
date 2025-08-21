//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_ITERATIONS 1000

// Percolation Simulator

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Initialize grid
    int grid[MAX_ROWS][MAX_COLS] = {0};

    // Initialize open sites
    int open_sites = 0;

    // Initialize percolation flag
    int percolation = 0;

    // Loop over iterations
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        // Randomly select a site
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;

        // Check if site is open
        if (grid[row][col] == 0) {
            // Open site
            grid[row][col] = 1;
            open_sites++;

            // Check if site is on the top row
            if (row == 0) {
                percolation = 1;
                break;
            }

            // Check if site is connected to an open site on the top row
            for (int j = 0; j < MAX_COLS; j++) {
                if (grid[row - 1][j] == 1) {
                    percolation = 1;
                    break;
                }
            }
        }
    }

    // Print results
    printf("Percolation probability: %f\n", (double) percolation / MAX_ITERATIONS);

    return 0;
}