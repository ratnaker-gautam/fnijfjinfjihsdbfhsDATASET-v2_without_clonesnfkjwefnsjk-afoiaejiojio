//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 20

// Define the probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Define the number of simulations to run
#define NUM_SIMULATIONS 1000

// Create a grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Generate a random number between 0 and 1
            double r = (double)rand() / (double)RAND_MAX;

            // If the random number is less than the open probability, then the cell is open
            if (r < OPEN_PROBABILITY) {
                grid[i][j] = 1;
            } else {
                grid[i][j] = 0;
            }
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

// Check if a cell is open
int is_open(int i, int j) {
    if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
        return 0;
    } else {
        return grid[i][j];
    }
}

// Check if a cell is part of the percolating cluster
int is_percolating(int i, int j) {
    if (!is_open(i, j)) {
        return 0;
    }

    // Check if the cell is already part of the percolating cluster
    if (grid[i][j] == 2) {
        return 1;
    }

    // Mark the cell as part of the percolating cluster
    grid[i][j] = 2;

    // Check if the cell is connected to any other cells in the percolating cluster
    return is_percolating(i-1, j) || is_percolating(i+1, j) || is_percolating(i, j-1) || is_percolating(i, j+1);
}

// Check if the grid percolates
int does_percolate() {
    // Check if any of the cells in the top row are part of the percolating cluster
    for (int i = 0; i < GRID_SIZE; i++) {
        if (is_percolating(i, 0)) {
            return 1;
        }
    }

    // Check if any of the cells in the bottom row are part of the percolating cluster
    for (int i = 0; i < GRID_SIZE; i++) {
        if (is_percolating(i, GRID_SIZE-1)) {
            return 1;
        }
    }

    // The grid does not percolate
    return 0;
}

// Run a simulation
int run_simulation() {
    // Initialize the grid
    init_grid();

    // Check if the grid percolates
    return does_percolate();
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Run the simulation multiple times
    int num_percolating = 0;
    for (int i = 0; i < NUM_SIMULATIONS; i++) {
        if (run_simulation()) {
            num_percolating++;
        }
    }

    // Print the results
    printf("Percolation probability: %f\n", (double)num_percolating / (double)NUM_SIMULATIONS);

    return 0;
}