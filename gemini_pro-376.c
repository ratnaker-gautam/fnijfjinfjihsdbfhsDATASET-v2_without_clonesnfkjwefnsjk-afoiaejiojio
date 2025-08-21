//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 100

// Define the probability of a site being open
#define P 0.5

// Define the number of iterations
#define ITERATIONS 1000000

// Create the grid
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (rand() < P * RAND_MAX);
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

// Check if the system percolates
int check_percolation() {
    // Check if the top row is connected to the bottom row
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[0][i] == 1) {
            // Recursively check if the site is connected to the bottom row
            if (check_path(i, 0)) {
                return 1;
            }
        }
    }

    // If no path is found, return 0
    return 0;
}

// Recursively check if a site is connected to the bottom row
int check_path(int i, int j) {
    // Check if the site is out of bounds
    if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
        return 0;
    }

    // Check if the site is closed
    if (grid[i][j] == 0) {
        return 0;
    }

    // Check if the site is already visited
    if (grid[i][j] == 2) {
        return 0;
    }

    // Mark the site as visited
    grid[i][j] = 2;

    // Recursively check the adjacent sites
    return check_path(i - 1, j) || check_path(i + 1, j) || check_path(i, j - 1) || check_path(i, j + 1);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    initialize_grid();

    // Print the grid
    print_grid();

    // Check if the system percolates
    int percolation = check_percolation();

    // Print the result
    printf("Percolation: %d\n", percolation);

    return 0;
}