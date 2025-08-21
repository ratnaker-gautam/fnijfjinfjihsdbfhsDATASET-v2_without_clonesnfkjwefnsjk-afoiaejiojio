//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITER 1000
#define MAX_SIZE 10
#define PERCENT_OPEN 0.3

int main() {
    int i, j, iter, size;
    float open_percent;
    int grid[MAX_SIZE][MAX_SIZE];
    int percolates;

    srand(time(NULL));

    // Initialize the grid
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = 0;
        }
    }

    // Run the simulation
    for (iter = 0; iter < MAX_ITER; iter++) {
        // Randomly open sites
        for (i = 0; i < MAX_SIZE; i++) {
            for (j = 0; j < MAX_SIZE; j++) {
                if (rand() % 100 < PERCENT_OPEN) {
                    grid[i][j] = 1;
                }
            }
        }

        // Check for percolation
        percolates = 0;
        for (i = 0; i < MAX_SIZE; i++) {
            for (j = 0; j < MAX_SIZE; j++) {
                if (grid[i][j] == 1) {
                    if (i == 0 || grid[i - 1][j] == 1 || grid[i][j - 1] == 1 || grid[i][j + 1] == 1 || grid[i + 1][j] == 1) {
                        percolates = 1;
                    }
                }
            }
        }

        // Print the grid
        printf("Iteration %d:\n", iter + 1);
        for (i = 0; i < MAX_SIZE; i++) {
            for (j = 0; j < MAX_SIZE; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }

        // Check if percolation has occurred
        if (percolates == 1) {
            printf("Percolation has occurred!\n");
            break;
        }
    }

    return 0;
}