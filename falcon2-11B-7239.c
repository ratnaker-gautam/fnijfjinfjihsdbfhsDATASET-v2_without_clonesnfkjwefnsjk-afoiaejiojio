//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: rigorous
#include <stdio.h>
#include <stdbool.h>

// Function to simulate a step of the game of life
void step(int grid[8][8]) {
    // Check all cells in the grid
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            // Count number of live neighbors
            int liveNeighbors = 0;

            // Check top neighbor
            if (i > 0) {
                liveNeighbors += grid[i-1][j];
            }

            // Check bottom neighbor
            if (i < 7) {
                liveNeighbors += grid[i+1][j];
            }

            // Check left neighbor
            if (j > 0) {
                liveNeighbors += grid[i][j-1];
            }

            // Check right neighbor
            if (j < 7) {
                liveNeighbors += grid[i][j+1];
            }

            // Update the cell
            grid[i][j] = (liveNeighbors == 2 || liveNeighbors == 3)? 1 : 0;
        }
    }
}

// Main function
int main() {
    // Create the initial state of the grid
    int grid[8][8] = {
        {1, 1, 0, 0, 0, 0, 0, 1},
        {0, 0, 1, 1, 1, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 0},
        {0, 0, 1, 1, 1, 0, 0, 0},
        {0, 0, 1, 1, 1, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 0, 0, 0, 0, 0, 1}
    };

    // Print the initial state
    printf("Initial state:\n");
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Simulate 20 steps
    for (int i = 0; i < 20; i++) {
        step(grid);
        printf("Step %d:\n", i+1);
        for (int j = 0; j < 8; j++) {
            for (int k = 0; k < 8; k++) {
                printf("%d ", grid[j][k]);
            }
            printf("\n");
        }
        printf("\n");
    }

    return 0;
}