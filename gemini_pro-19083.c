//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define HEIGHT 20
#define WIDTH  20
#define ITERATIONS 100
#define ALIVE '#'
#define DEAD ' '

int main() {
    // Initialize the grid.
    char grid[HEIGHT][WIDTH];
    memset(grid, DEAD, sizeof(grid));

    // Seed the grid with some random cells.
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = ALIVE;
            }
        }
    }

    // Print the grid.
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }

    // Run the simulation.
    for (int iteration = 0; iteration < ITERATIONS; iteration++) {
        // Create a new grid to store the updated state of the cells.
        char new_grid[HEIGHT][WIDTH];
        memset(new_grid, DEAD, sizeof(new_grid));

        // Update the state of each cell.
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                int num_neighbors = 0;
                // Count the number of living neighbors.
                for (int di = -1; di <= 1; di++) {
                    for (int dj = -1; dj <= 1; dj++) {
                        if (i + di >= 0 && i + di < HEIGHT && j + dj >= 0 && j + dj < WIDTH &&
                            (di != 0 || dj != 0) && grid[i + di][j + dj] == ALIVE) {
                            num_neighbors++;
                        }
                    }
                }

                // Update the cell's state based on the number of living neighbors.
                if (grid[i][j] == ALIVE) {
                    if (num_neighbors == 2 || num_neighbors == 3) {
                        new_grid[i][j] = ALIVE;
                    } else {
                        new_grid[i][j] = DEAD;
                    }
                } else {
                    if (num_neighbors == 3) {
                        new_grid[i][j] = ALIVE;
                    } else {
                        new_grid[i][j] = DEAD;
                    }
                }
            }
        }

        // Copy the new grid over the old grid.
        memcpy(grid, new_grid, sizeof(grid));

        // Print the grid.
        printf("\n");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", grid[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}