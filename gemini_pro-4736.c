//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 50

// Define the number of generations
#define NUM_GENERATIONS 100

// Define the probability of a cell being alive
#define ALIVE_PROBABILITY 0.2

// Define the grid
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Randomly set each cell to alive or dead
            grid[i][j] = (rand() < (RAND_MAX * ALIVE_PROBABILITY)) ? 1 : 0;
        }
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Print the cell as alive or dead
            printf("%c", grid[i][j] ? '*' : ' ');
        }
        printf("\n");
    }
}

// Function to update the grid
void update_grid() {
    // Create a temporary grid to store the updated values
    int temp_grid[GRID_SIZE][GRID_SIZE];

    // Iterate over each cell in the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Count the number of alive neighbors
            int num_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    // Wrap around the edges of the grid
                    int neighbor_i = (i + k + GRID_SIZE) % GRID_SIZE;
                    int neighbor_j = (j + l + GRID_SIZE) % GRID_SIZE;

                    // Count the alive neighbor
                    num_neighbors += grid[neighbor_i][neighbor_j];
                }
            }

            // Update the cell based on the number of alive neighbors
            if (grid[i][j]) {
                // Alive cell dies if it has less than 2 or more than 3 alive neighbors
                temp_grid[i][j] = (num_neighbors == 2 || num_neighbors == 3) ? 1 : 0;
            } else {
                // Dead cell comes to life if it has exactly 3 alive neighbors
                temp_grid[i][j] = (num_neighbors == 3) ? 1 : 0;
            }
        }
    }

    // Copy the updated values back to the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = temp_grid[i][j];
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    initialize_grid();

    // Print the initial grid
    printf("Initial grid:\n");
    print_grid();

    // Update the grid for a number of generations
    for (int i = 0; i < NUM_GENERATIONS; i++) {
        // Update the grid
        update_grid();

        // Print the updated grid
        printf("\nGeneration %d:\n", i + 1);
        print_grid();
    }

    return 0;
}