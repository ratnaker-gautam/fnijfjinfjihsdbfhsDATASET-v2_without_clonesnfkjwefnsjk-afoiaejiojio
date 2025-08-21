//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Create a grid of cells
    int gridSize = 30;
    int grid[gridSize][gridSize];
    for (int i = 0; i < gridSize; i++) {
        for (int j = 0; j < gridSize; j++) {
            grid[i][j] = 0;
        }
    }

    // Initialize the grid with random alive cells
    srand(time(NULL));
    for (int i = 0; i < gridSize; i++) {
        for (int j = 0; j < gridSize; j++) {
            grid[i][j] = (rand() % 2) == 0;
        }
    }

    // Print the initial grid
    printf("Initial grid:\n");
    for (int i = 0; i < gridSize; i++) {
        for (int j = 0; j < gridSize; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Game loop
    while (1) {
        // Update the next generation
        int nextGen[gridSize][gridSize];
        for (int i = 0; i < gridSize; i++) {
            for (int j = 0; j < gridSize; j++) {
                int aliveNeighbors = 0;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (i + k >= 0 && i + k < gridSize && j + l >= 0 && j + l < gridSize) {
                            aliveNeighbors += grid[i + k][j + l];
                        }
                    }
                }
                nextGen[i][j] = (grid[i][j] == 0 || aliveNeighbors < 2 || aliveNeighbors > 3)? 0 : 1;
            }
        }

        // Print the next generation
        printf("Next generation:\n");
        for (int i = 0; i < gridSize; i++) {
            for (int j = 0; j < gridSize; j++) {
                printf("%d ", nextGen[i][j]);
            }
            printf("\n");
        }

        // Update the current generation
        for (int i = 0; i < gridSize; i++) {
            for (int j = 0; j < gridSize; j++) {
                grid[i][j] = nextGen[i][j];
            }
        }

        // Wait for a key press
        printf("Press any key to continue...\n");
        getchar();
    }

    return 0;
}