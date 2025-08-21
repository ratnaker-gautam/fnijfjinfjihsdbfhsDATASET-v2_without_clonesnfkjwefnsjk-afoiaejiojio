//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define OPEN_PROBABILITY 0.5

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create and initialize the grid
    int grid[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (rand() < OPEN_PROBABILITY * RAND_MAX);
        }
    }

    // Print the initial grid
    printf("Initial grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Perform the percolation test
    int open_sites = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j]) {
                open_sites++;
            }
        }
    }

    // Print the number of open sites
    printf("Number of open sites: %d\n", open_sites);

    // Check if the grid percolates
    int percolates = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[i][0] && grid[i][GRID_SIZE - 1]) {
            percolates = 1;
            break;
        }
    }

    // Print the result
    if (percolates) {
        printf("The grid percolates!\n");
    } else {
        printf("The grid does not percolate.\n");
    }

    return 0;
}