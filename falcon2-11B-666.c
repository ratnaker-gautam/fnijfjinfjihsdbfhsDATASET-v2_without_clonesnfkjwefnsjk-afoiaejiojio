//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    // Define the size of the grid
    int rows = 50;
    int cols = 50;

    // Initialize the grid with random cells
    int grid[rows][cols];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Print the initial grid
    printf("Initial Grid:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Print the updated grid after each generation
    int generations = 0;
    while (generations < 10) {
        generations++;

        // Count the number of live cells in the grid
        int live_cells = 0;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j]) {
                    live_cells++;
                }
            }
        }

        // Update the grid according to the rules of the Game of Life
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                int neighbors = 0;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (i + k >= 0 && j + l >= 0 && i + k < rows && j + l < cols) {
                            neighbors++;
                        }
                    }
                }

                if (grid[i][j]) {
                    // Live cell
                    if (neighbors < 2 || neighbors > 3) {
                        grid[i][j] = 0;
                    }
                } else {
                    // Dead cell
                    if (neighbors == 3) {
                        grid[i][j] = 1;
                    }
                }
            }
        }

        // Print the updated grid
        printf("Generation %d:\n", generations);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}