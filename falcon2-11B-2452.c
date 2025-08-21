//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: modular
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Initialise the grid
    int grid[8][8] = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    // Print the initial grid
    printf("Initial grid:\n");
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Simulate the game of life
    for (int i = 0; i < 30; i++) {
        for (int j = 0; j < 8; j++) {
            for (int k = 0; k < 8; k++) {
                // Count live neighbours
                int liveNeighbours = 0;
                if (j > 0) {
                    liveNeighbours += grid[j-1][k];
                }
                if (j < 7) {
                    liveNeighbours += grid[j+1][k];
                }
                if (k > 0) {
                    liveNeighbours += grid[j][k-1];
                }
                if (k < 7) {
                    liveNeighbours += grid[j][k+1];
                }
                if (i > 0) {
                    liveNeighbours += grid[i-1][j];
                }
                if (i < 7) {
                    liveNeighbours += grid[i+1][j];
                }

                // Update the grid
                if (grid[j][k] && (liveNeighbours < 2 || liveNeighbours > 3)) {
                    grid[j][k] = 0;
                } else if (!grid[j][k] && liveNeighbours == 3) {
                    grid[j][k] = 1;
                }
            }
        }
    }

    // Print the final grid
    printf("Final grid:\n");
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}