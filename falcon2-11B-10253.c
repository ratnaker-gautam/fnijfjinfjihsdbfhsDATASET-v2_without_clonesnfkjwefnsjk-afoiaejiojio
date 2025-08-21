//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: puzzling
// This is a C program to simulate percolation.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize the grid
    int grid[100][100];
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            grid[i][j] = 0;
        }
    }

    // Set up the initial state of the grid
    for (int i = 0; i < 50; i++) {
        grid[i][i] = 1;
    }

    // Simulate the percolation process
    for (int i = 0; i < 10000; i++) {
        int active = 0;
        int active_neighbors = 0;

        // Check each cell and its neighbors
        for (int j = 0; j < 100; j++) {
            for (int k = 0; k < 100; k++) {
                int cell = grid[j][k];
                if (cell == 1) {
                    active = 1;
                    active_neighbors++;
                }

                // Check if a neighboring cell is active
                if (j > 0 && grid[j - 1][k] == 1) {
                    active = 1;
                    active_neighbors++;
                }
                if (j < 99 && grid[j + 1][k] == 1) {
                    active = 1;
                    active_neighbors++;
                }
                if (k > 0 && grid[j][k - 1] == 1) {
                    active = 1;
                    active_neighbors++;
                }
                if (k < 99 && grid[j][k + 1] == 1) {
                    active = 1;
                    active_neighbors++;
                }
            }
        }

        // If the active cells form a cluster, it is a percolation
        if (active >= 50) {
            printf("Percolation detected at iteration %d\n", i);
            break;
        }
    }

    // Print the final state of the grid
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}