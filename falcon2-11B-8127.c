//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Define constants
    const int WIDTH = 50;
    const int HEIGHT = 50;
    const int SIMULATION_TIME = 1000;
    const int PERCOLATION_PROBABILITY = 0.5;

    // Allocate memory for grid
    int *grid = malloc(WIDTH * HEIGHT * sizeof(int));
    if (grid == NULL) {
        fprintf(stderr, "Failed to allocate memory for grid\n");
        exit(1);
    }

    // Initialize grid with 0s
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        grid[i] = 0;
    }

    // Set random number generator seed
    srand(time(NULL));

    // Simulate percolation
    for (int i = 0; i < SIMULATION_TIME; i++) {
        int row = rand() % WIDTH;
        int col = rand() % HEIGHT;
        if (rand() % 100 <= PERCOLATION_PROBABILITY) {
            grid[row * HEIGHT + col] = 1;
            int connected_count = 0;

            // Check if connected
            for (int j = 0; j < WIDTH * HEIGHT; j++) {
                if (grid[j]) {
                    connected_count++;
                }
            }

            // If connected, print message
            if (connected_count > 0) {
                printf("Percolation occurred at (%d, %d)\n", row, col);
            }
        }
    }

    // Free memory
    free(grid);

    return 0;
}