//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 20
#define NEIGHBORS 8

int main(void) {
    int grid[GRID_SIZE][GRID_SIZE];
    int new_grid[GRID_SIZE][GRID_SIZE];
    int i, j, k, count;

    // Initialize the grid with random values
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Print the initial grid
    printf("Initial grid:\n");
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            printf("%d", grid[i][j]);
        }
        printf("\n");
    }

    // Iterate over the grid for 100 generations
    for (k = 0; k < 100; k++) {
        // Count the number of living neighbors for each cell
        for (i = 0; i < GRID_SIZE; i++) {
            for (j = 0; j < GRID_SIZE; j++) {
                count = 0;
                for (int m = -1; m <= 1; m++) {
                    for (int n = -1; n <= 1; n++) {
                        if (i + m >= 0 && i + m < GRID_SIZE && j + n >= 0 && j + n < GRID_SIZE) {
                            count += grid[i + m][j + n];
                        }
                    }
                }
                count -= grid[i][j];

                // Apply the rules of the Game of Life
                if (grid[i][j] == 1 && (count < 2 || count > 3)) {
                    new_grid[i][j] = 0;
                } else if (grid[i][j] == 0 && count == 3) {
                    new_grid[i][j] = 1;
                } else {
                    new_grid[i][j] = grid[i][j];
                }
            }
        }

        // Copy the new grid to the old grid
        memcpy(grid, new_grid, sizeof(grid));

        // Print the grid
        printf("Generation %d:\n", k + 1);
        for (i = 0; i < GRID_SIZE; i++) {
            for (j = 0; j < GRID_SIZE; j++) {
                printf("%d", grid[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}