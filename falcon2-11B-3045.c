//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the size of the grid
#define SIZE 20

int main() {
    // Initialize the grid with random values
    int grid[SIZE][SIZE] = {0};
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Print the initial grid
    printf("Initial Grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Game of Life rules
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            // Count the number of live neighbors
            int liveNeighbors = 0;

            // Check the neighbors
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < SIZE && j + l >= 0 && j + l < SIZE) {
                        liveNeighbors++;
                    }
                }
            }

            // Apply the rules
            if (grid[i][j] == 1) {
                // Live cell with 2 or 3 neighbors
                if (liveNeighbors == 2 || liveNeighbors == 3) {
                    grid[i][j] = 1;
                }
                // Live cell with fewer than 2 or more than 3 neighbors
                else {
                    grid[i][j] = 0;
                }
            }
            // Dead cell with exactly 3 neighbors
            else if (liveNeighbors == 3) {
                grid[i][j] = 1;
            }
        }
    }

    // Print the next generation
    printf("Next Generation:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}