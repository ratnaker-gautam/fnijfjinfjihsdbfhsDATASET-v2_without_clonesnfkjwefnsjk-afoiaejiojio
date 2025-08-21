//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define GRID_SIZE 10 // The size of the grid
#define PERCOLATION_THRESHOLD 0.592746098 // The percolation threshold for a 2D square lattice

// Grid
int grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0; // Initialize all cells to be closed
        }
    }
}

// Function to open a cell
void open_cell(int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return; // Check if the cell is within the grid
    }
    if (grid[x][y] == 1) {
        return; // Check if the cell is already open
    }
    grid[x][y] = 1; // Open the cell
}

// Function to check if a cell is open
int is_open(int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return 0; // Check if the cell is within the grid
    }
    return grid[x][y] == 1; // Return whether the cell is open
}

// Function to check if the system percolates
int does_percolate() {
    // Check if there is a path of open cells from the top to the bottom of the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        if (is_open(i, 0)) { // Check if the cell at the top of the grid is open
            for (int j = 0; j < GRID_SIZE; j++) {
                if (is_open(j, GRID_SIZE - 1)) { // Check if the cell at the bottom of the grid is open
                    return 1; // If there is a path of open cells, return true
                }
            }
        }
    }
    return 0; // If there is no path of open cells, return false
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]); // Print the cell
        }
        printf("\n"); // Newline
    }
}

int main() {
    // Introspection time! Let's talk about what this program does.
    printf("This program simulates a percolation process on a 2D square lattice.\n");
    printf("It starts with a grid of closed cells and then randomly opens cells until the system percolates.\n");
    printf("Percolation means that there is a path of open cells from the top to the bottom of the grid.\n");
    printf("The percolation threshold for a 2D square lattice is approximately 0.592746098.\n");
    printf("\n");

    // Initialize the grid
    init_grid();

    // Open cells randomly until the system percolates
    srand(time(NULL)); // Seed the random number generator
    int num_open_cells = 0;
    while (!does_percolate()) {
        int x = rand() % GRID_SIZE; // Randomly choose a cell
        int y = rand() % GRID_SIZE;
        open_cell(x, y);
        num_open_cells++;
    }

    // Print the grid
    printf("The grid after percolation:\n");
    print_grid();
    printf("\n");

    // Calculate the fraction of open cells
    double fraction_open = (double)num_open_cells / (GRID_SIZE * GRID_SIZE);
    printf("Fraction of open cells: %f\n", fraction_open);

    // Check if the fraction of open cells is close to the percolation threshold
    if (fabs(fraction_open - PERCOLATION_THRESHOLD) < 0.01) {
        printf("The fraction of open cells is close to the percolation threshold.\n");
    } else {
        printf("The fraction of open cells is not close to the percolation threshold.\n");
    }

    return 0;
}