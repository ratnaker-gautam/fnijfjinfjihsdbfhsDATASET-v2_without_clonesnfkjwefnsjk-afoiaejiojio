//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25
#define N_GEN 100

int main() {
    // Create the grid
    bool grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Run the simulation
    for (int n = 0; n < N_GEN; n++) {
        // Create a temporary grid to store the new values
        bool new_grid[HEIGHT][WIDTH];

        // Iterate over each cell
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                // Count the number of living neighbors
                int num_neighbors = 0;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (k == 0 && l == 0) {
                            continue;
                        }
                        int x = (i + k + HEIGHT) % HEIGHT;
                        int y = (j + l + WIDTH) % WIDTH;
                        num_neighbors += grid[x][y];
                    }
                }

                // Update the cell's state
                if (grid[i][j]) {
                    new_grid[i][j] = num_neighbors == 2 || num_neighbors == 3;
                } else {
                    new_grid[i][j] = num_neighbors == 3;
                }
            }
        }

        // Copy the new grid to the original grid
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                grid[i][j] = new_grid[i][j];
            }
        }

        // Print the grid
        printf("\nGeneration %d\n", n + 1);
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", grid[i][j] ? 'O' : ' ');
            }
            printf("\n");
        }
    }

    return 0;
}