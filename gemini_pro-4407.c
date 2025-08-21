//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid size
#define GRID_SIZE 20

// Probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Number of iterations to run the simulation
#define ITERATIONS 1000

// Initialize the grid
void init_grid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (rand() < RAND_MAX * OPEN_PROBABILITY) ? 1 : 0;
        }
    }
}

// Print the grid
void print_grid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Check if a cell is open
int is_open(int grid[GRID_SIZE][GRID_SIZE], int i, int j) {
    return grid[i][j] == 1;
}

// Check if a cell is on the edge of the grid
int is_edge(int i, int j) {
    return i == 0 || i == GRID_SIZE - 1 || j == 0 || j == GRID_SIZE - 1;
}

// Check if a cell is part of a percolating cluster
int is_percolating(int grid[GRID_SIZE][GRID_SIZE], int i, int j) {
    if (!is_open(grid, i, j)) {
        return 0;
    }

    if (is_edge(i, j)) {
        return 1;
    }

    return is_percolating(grid, i - 1, j) ||
           is_percolating(grid, i + 1, j) ||
           is_percolating(grid, i, j - 1) ||
           is_percolating(grid, i, j + 1);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a grid
    int grid[GRID_SIZE][GRID_SIZE];

    // Initialize the grid
    init_grid(grid);

    // Print the grid
    print_grid(grid);

    // Check if the grid percolates
    int percolates = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (is_percolating(grid, i, j)) {
                percolates = 1;
                break;
            }
        }
    }

    // Print the result
    printf("The grid %s percolate.\n", percolates ? "does" : "does not");

    return 0;
}