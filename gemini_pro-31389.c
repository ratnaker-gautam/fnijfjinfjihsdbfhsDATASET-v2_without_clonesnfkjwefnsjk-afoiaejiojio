//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 20

// Define the number of generations
#define GENERATIONS 100

// Define the probability of a cell being alive
#define ALIVE_PROBABILITY 0.5

// Create the game grid
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the game grid
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Generate a random number between 0 and 1
            double r = (double)rand() / (double)RAND_MAX;

            // If the random number is less than the probability of a cell being alive, then the cell is alive
            if (r < ALIVE_PROBABILITY) {
                grid[i][j] = 1;
            } else {
                grid[i][j] = 0;
            }
        }
    }
}

// Print the game grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // If the cell is alive, then print an asterisk
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Update the game grid
void update_grid() {
    // Create a temporary grid to store the new values
    int new_grid[GRID_SIZE][GRID_SIZE];

    // Loop through each cell in the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Count the number of alive neighbors
            int num_alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    // If the neighbor is within the grid and is alive, then increment the count
                    if (i + k >= 0 && i + k < GRID_SIZE && j + l >= 0 && j + l < GRID_SIZE && grid[i + k][j + l] == 1) {
                        num_alive_neighbors++;
                    }
                }
            }

            // Update the cell based on the number of alive neighbors
            if (grid[i][j] == 1) {
                // If the cell is alive, then it will stay alive if it has 2 or 3 alive neighbors
                if (num_alive_neighbors == 2 || num_alive_neighbors == 3) {
                    new_grid[i][j] = 1;
                } else {
                    new_grid[i][j] = 0;
                }
            } else {
                // If the cell is dead, then it will come to life if it has exactly 3 alive neighbors
                if (num_alive_neighbors == 3) {
                    new_grid[i][j] = 1;
                } else {
                    new_grid[i][j] = 0;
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

// Run the game
void run_game() {
    // Initialize the game grid
    init_grid();

    // Print the initial game grid
    print_grid();

    // Loop through the generations
    for (int i = 0; i < GENERATIONS; i++) {
        // Update the game grid
        update_grid();

        // Print the updated game grid
        print_grid();
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Run the game
    run_game();

    return 0;
}