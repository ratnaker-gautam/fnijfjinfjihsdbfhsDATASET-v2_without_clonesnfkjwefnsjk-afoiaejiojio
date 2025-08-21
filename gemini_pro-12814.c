//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: peaceful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Grid dimensions
#define GRID_WIDTH 10
#define GRID_HEIGHT 10

// Constants for cell types
#define CELL_OPEN 1
#define CELL_CLOSED 0

// Function to generate a random grid
void generate_grid(int grid[GRID_WIDTH][GRID_HEIGHT]) {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Function to print the grid
void print_grid(int grid[GRID_WIDTH][GRID_HEIGHT]) {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell is open
int is_open(int grid[GRID_WIDTH][GRID_HEIGHT], int i, int j) {
    return grid[i][j] == CELL_OPEN;
}

// Function to check if a cell is closed
int is_closed(int grid[GRID_WIDTH][GRID_HEIGHT], int i, int j) {
    return grid[i][j] == CELL_CLOSED;
}

// Function to check if a cell is on the edge of the grid
int is_edge(int i, int j) {
    return i == 0 || i == GRID_WIDTH - 1 || j == 0 || j == GRID_HEIGHT - 1;
}

// Function to check if a cell is adjacent to an open cell
int is_adjacent_to_open(int grid[GRID_WIDTH][GRID_HEIGHT], int i, int j) {
    for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
            if (di == 0 && dj == 0) {
                continue;
            }
            int ii = i + di;
            int jj = j + dj;
            if (ii >= 0 && ii < GRID_WIDTH && jj >= 0 && jj < GRID_HEIGHT && is_open(grid, ii, jj)) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to simulate the percolation process
int simulate_percolation(int grid[GRID_WIDTH][GRID_HEIGHT]) {
    // Initialize the percolation status of each cell
    int percolation_status[GRID_WIDTH][GRID_HEIGHT];
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            percolation_status[i][j] = 0;
        }
    }

    // Iterate over the cells from top to bottom
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            // If the cell is open and on the edge of the grid, then it is part of the percolating cluster
            if (is_open(grid, i, j) && is_edge(i, j)) {
                percolation_status[i][j] = 1;
            }
            // If the cell is open and adjacent to an open cell, then it is part of the percolating cluster
            else if (is_open(grid, i, j) && is_adjacent_to_open(grid, i, j)) {
                percolation_status[i][j] = 1;
            }
        }
    }

    // Check if the percolation status of the bottom row is all 1s
    int percolation_complete = 1;
    for (int i = 0; i < GRID_WIDTH; i++) {
        if (percolation_status[i][GRID_HEIGHT - 1] == 0) {
            percolation_complete = 0;
            break;
        }
    }

    // Return the percolation status
    return percolation_complete;
}

// Main function
int main() {
    // Initialize the random seed
    srand(time(NULL));

    // Generate a random grid
    int grid[GRID_WIDTH][GRID_HEIGHT];
    generate_grid(grid);

    // Print the grid
    printf("Grid:\n");
    print_grid(grid);

    // Simulate the percolation process
    int percolation_complete = simulate_percolation(grid);

    // Print the percolation status
    printf("Percolation complete: %d\n", percolation_complete);

    return 0;
}