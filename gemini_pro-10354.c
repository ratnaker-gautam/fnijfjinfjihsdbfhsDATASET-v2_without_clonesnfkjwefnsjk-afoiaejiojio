//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: complete
#include <stdio.h>
#include <stdlib.h>

// Define the size of the grid
#define GRID_SIZE 10

// Create a 2D array to represent the grid
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Randomly initialize each cell to be either alive (1) or dead (0)
            grid[i][j] = rand() % 2;
        }
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Print the cell as either 'X' (alive) or ' ' (dead)
            printf("%c ", grid[i][j] ? 'X' : ' ');
        }
        printf("\n");
    }
}

// Function to update the grid
void update_grid() {
    // Create a temporary grid to store the updated values
    int temp_grid[GRID_SIZE][GRID_SIZE];

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Count the number of alive neighbors
            int num_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    // Skip the current cell
                    if (k == 0 && l == 0) {
                        continue;
                    }

                    // Check if the neighbor is within the grid and is alive
                    int neighbor_x = i + k;
                    int neighbor_y = j + l;
                    if (neighbor_x >= 0 && neighbor_x < GRID_SIZE && neighbor_y >= 0 && neighbor_y < GRID_SIZE && grid[neighbor_x][neighbor_y]) {
                        num_neighbors++;
                    }
                }
            }

            // Update the cell based on the number of alive neighbors
            switch (num_neighbors) {
                case 2:
                    // If the cell is alive and has 2 neighbors, it remains alive
                    temp_grid[i][j] = grid[i][j];
                    break;
                case 3:
                    // If the cell is either alive or dead and has 3 neighbors, it becomes alive
                    temp_grid[i][j] = 1;
                    break;
                default:
                    // If the cell is alive and has less than 2 or more than 3 neighbors, it dies
                    // If the cell is dead and has exactly 3 neighbors, it becomes alive
                    temp_grid[i][j] = 0;
            }
        }
    }

    // Copy the updated values to the original grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = temp_grid[i][j];
        }
    }
}

// Main function
int main() {
    // Initialize the grid
    initialize_grid();

    // Print the initial grid
    printf("Initial grid:\n");
    print_grid();

    // Update the grid 10 times
    for (int i = 0; i < 10; i++) {
        printf("\nGeneration %d:\n", i + 1);
        update_grid();
        print_grid();
    }

    return 0;
}