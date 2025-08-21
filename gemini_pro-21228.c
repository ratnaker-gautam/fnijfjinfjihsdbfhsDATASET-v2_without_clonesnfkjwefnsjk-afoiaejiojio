//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: energetic
// A fiery percolation simulator, igniting clusters of molten pixels with a spark of randomness!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size and probability of ignition
#define GRID_SIZE 400
#define IGNITION_PROBABILITY 0.5

// Initialize the grid with random ignition states
void initGrid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (rand() / (RAND_MAX + 1.0)) < IGNITION_PROBABILITY;
        }
    }
}

// Simulate the spread of fire by examining adjacent pixels
void simulateSpread(int grid[GRID_SIZE][GRID_SIZE]) {
    int i, j, neighborCount;

    // Iterate over each pixel
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            // Skip if the pixel is not ignited
            if (!grid[i][j]) continue;

            // Count the number of burning neighbors
            neighborCount = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    // Ignore out-of-bounds pixels
                    if (i + k < 0 || i + k >= GRID_SIZE || j + l < 0 || j + l >= GRID_SIZE) continue;

                    // Increment neighbor count if the neighbor is burning
                    if (grid[i + k][j + l]) neighborCount++;
                }
            }

            // If the pixel has more than two burning neighbors, it becomes molten
            grid[i][j] = neighborCount > 2;
        }
    }
}

// Print the grid as a fiery ASCII representation
void printGrid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Use colors to represent different states:
            // 0: Black (unignited)
            // 1: Red (burning)
            // 2: Orange (molten)
            printf("\033[48;2;%d;%d;%dm  ", grid[i][j] * 255, (2 - grid[i][j]) * 128, 0);
        }
        printf("\n");
    }
    printf("\033[0m"); // Reset terminal colors
}

// Main function to ignite the simulation
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Initialize the grid
    int grid[GRID_SIZE][GRID_SIZE];
    initGrid(grid);

    // Simulate the spread of fire until a large cluster forms
    int clusterSize = 0;
    while (clusterSize < GRID_SIZE * GRID_SIZE / 10) {
        // Simulate one step of fire spread
        simulateSpread(grid);

        // Calculate the current cluster size
        clusterSize = 0;
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (grid[i][j] == 2) clusterSize++;
            }
        }
    }

    // Print the final grid
    printGrid(grid);

    return 0;
}