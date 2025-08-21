//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

// Constants
#define GRID_SIZE 20
#define DEAD 0
#define ALIVE 1

// Create a grid
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = DEAD;
        }
    }
}

// Print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Update the grid
void update_grid() {
    int new_grid[GRID_SIZE][GRID_SIZE];

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int num_neighbors = 0;

            // Check the neighbors
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    int x = (i + k + GRID_SIZE) % GRID_SIZE;
                    int y = (j + l + GRID_SIZE) % GRID_SIZE;

                    if (grid[x][y] == ALIVE && !(k == 0 && l == 0)) {
                        num_neighbors++;
                    }
                }
            }

            // Update the new grid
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

    // Copy the new grid to the old grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    // Initialize the grid
    init_grid();

    // Set up the initial pattern
    grid[10][10] = ALIVE;
    grid[10][11] = ALIVE;
    grid[10][12] = ALIVE;

    // Run the simulation
    for (int i = 0; i < 100; i++) {
        // Print the grid
        print_grid();

        // Update the grid
        update_grid();

        // Sleep for a while
        sleep(1);
    }

    return 0;
}