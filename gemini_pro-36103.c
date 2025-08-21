//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: energetic
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

// Constants
#define GRID_SIZE 100
#define PERCOLATION_THRESHOLD 0.5927

// Grid of cells
bool grid[GRID_SIZE][GRID_SIZE];

// Function to open a cell
void open_cell(int x, int y) {
    // Check if the cell is already open
    if (grid[x][y]) {
        return;
    }

    // Open the cell
    grid[x][y] = true;

    // Check if the cell is part of a cluster that percolates
    if (x == 0 || y == 0 || x == GRID_SIZE - 1 || y == GRID_SIZE - 1) {
        printf("The system percolates!\n");
        exit(0);
    } else {
        // Check the adjacent cells
        if (grid[x - 1][y]) {
            open_cell(x - 1, y);
        }
        if (grid[x + 1][y]) {
            open_cell(x + 1, y);
        }
        if (grid[x][y - 1]) {
            open_cell(x, y - 1);
        }
        if (grid[x][y + 1]) {
            open_cell(x, y + 1);
        }
    }
}

// Function to generate a random grid
void generate_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Generate a random number between 0 and 1
            double r = (double)rand() / (double)RAND_MAX;

            // Open the cell if the random number is greater than the percolation threshold
            if (r > PERCOLATION_THRESHOLD) {
                grid[i][j] = true;
            }
        }
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Print the cell as a character
            printf("%c", grid[i][j] ? '#' : '.');
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Generate a random grid
    generate_grid();

    // Print the grid
    print_grid();

    // Open a cell at the top left corner
    open_cell(0, 0);

    return 0;
}