//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: cheerful
#include <stdio.h>

#define ROWS 20
#define COLS 30

int main() {
    int grid[ROWS][COLS];

    // Initialize the grid
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }

    // Print initial grid
    printf("Initial Grid:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Main loop
    while (1) {
        // Print current grid
        printf("Current Grid:\n");
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }

        // Update grid based on rules of Game of Life
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                // Check if cell is alive
                if (grid[i][j] == 1) {
                    // Count neighbors
                    int neighbors = 0;
                    if (i > 0 && grid[i-1][j] == 1) neighbors++;
                    if (j > 0 && grid[i][j-1] == 1) neighbors++;
                    if (i < ROWS-1 && grid[i+1][j] == 1) neighbors++;
                    if (j < COLS-1 && grid[i][j+1] == 1) neighbors++;
                    if (i > 0 && j > 0 && grid[i-1][j-1] == 1) neighbors++;
                    if (i > 0 && j < COLS-1 && grid[i-1][j+1] == 1) neighbors++;
                    if (i < ROWS-1 && j > 0 && grid[i+1][j-1] == 1) neighbors++;
                    if (i < ROWS-1 && j < COLS-1 && grid[i+1][j+1] == 1) neighbors++;

                    // Update cell based on number of neighbors
                    if (neighbors == 2 || neighbors == 3) grid[i][j] = 1;
                    else grid[i][j] = 0;
                }
            }
        }

        // Print updated grid
        printf("Updated Grid:\n");
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}