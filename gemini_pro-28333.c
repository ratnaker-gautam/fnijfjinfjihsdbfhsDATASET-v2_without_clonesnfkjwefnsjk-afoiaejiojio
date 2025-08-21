//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define PROBABILITY 0.5

int grid[GRID_SIZE][GRID_SIZE];

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Initialize grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (rand() < RAND_MAX * PROBABILITY) ? 1 : 0;
        }
    }

    // Print grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Check for percolation
    int percolates = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[i][0] == 1) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (grid[i][j] == 0) {
                    break;
                }
                if (j == GRID_SIZE - 1) {
                    percolates = 1;
                    break;
                }
            }
        }
    }

    // Print result
    if (percolates) {
        printf("The grid percolates.\n");
    } else {
        printf("The grid does not percolate.\n");
    }

    return 0;
}