//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define GRID_SIZE 20
#define PERCOLATION_THRESHOLD 0.592746 // Theoretical percolation threshold for a 2D square lattice

// Grid of cells
bool grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = false;
        }
    }
}

// Function to open a cell at the given coordinates
void open_cell(int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return;
    }
    grid[x][y] = true;
}

// Function to check if a cell is open
bool is_open(int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return false;
    }
    return grid[x][y];
}

// Function to check if a cell is part of the percolating cluster
bool is_percolating(int x, int y) {
    if (!is_open(x, y)) {
        return false;
    }
    // Check if the cell is connected to the top of the grid
    if (y == 0) {
        return true;
    }
    // Check if the cell is connected to any of its open neighbors
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            if (is_percolating(x + i, y + j)) {
                return true;
            }
        }
    }
    return false;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    init_grid();

    // Open cells randomly until the percolation threshold is reached
    int num_open_cells = 0;
    while ((double)num_open_cells / (GRID_SIZE * GRID_SIZE) < PERCOLATION_THRESHOLD) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        open_cell(x, y);
        num_open_cells++;
    }

    // Check if the grid percolates
    bool percolates = false;
    for (int i = 0; i < GRID_SIZE; i++) {
        if (is_percolating(i, GRID_SIZE - 1)) {
            percolates = true;
            break;
        }
    }

    // Print the results
    printf("Number of open cells: %d\n", num_open_cells);
    printf("Percolates: %s\n", percolates ? "true" : "false");

    return 0;
}