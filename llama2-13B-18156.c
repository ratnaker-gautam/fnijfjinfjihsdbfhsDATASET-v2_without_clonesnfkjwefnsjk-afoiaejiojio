//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Define the grid size
#define GRID_SIZE 100

// Define the cell states
#define ALIVE 1
#define DEAD 0

// Define the generation number
int generation = 0;

// Define the grid as a 2D array
int grid[GRID_SIZE][GRID_SIZE];

// Function to print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == ALIVE) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

// Function to update the grid
void update_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Check the cell's neighbors
            int num_alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) {
                        continue; // Don't count the current cell
                    }
                    if (grid[i + k][j + l] == ALIVE) {
                        num_alive_neighbors++;
                    }
                }
            }

            // Apply the rules
            if (grid[i][j] == DEAD && num_alive_neighbors == 3) {
                grid[i][j] = ALIVE;
            } else if (grid[i][j] == ALIVE && num_alive_neighbors < 2 && num_alive_neighbors > 0) {
                grid[i][j] = DEAD;
            } else {
                // Do nothing
            }
        }
    }
}

// Main function
int main() {
    // Initialize the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = DEAD;
        }
    }

    // Print the initial grid
    print_grid();

    // Start the game loop
    for (int i = 0; i < 100; i++) {
        update_grid();
        generation++;
        print_grid();
    }

    return 0;
}