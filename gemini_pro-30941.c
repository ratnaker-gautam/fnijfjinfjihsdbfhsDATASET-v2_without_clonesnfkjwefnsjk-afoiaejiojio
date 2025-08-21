//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define GRID_WIDTH 20
#define GRID_HEIGHT 20

// Probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Types of cells
typedef enum {
    CELL_CLOSED,
    CELL_OPEN
} cell_type;

// Grid of cells
cell_type grid[GRID_WIDTH][GRID_HEIGHT];

// Function to initialize the grid
void initialize_grid() {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            grid[i][j] = (rand() < RAND_MAX * OPEN_PROBABILITY) ? CELL_OPEN : CELL_CLOSED;
        }
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            printf("%c ", grid[i][j] == CELL_OPEN ? 'O' : 'X');
        }
        printf("\n");
    }
}

// Function to check if a cell is open
int is_open(int x, int y) {
    return grid[x][y] == CELL_OPEN;
}

// Function to check if a site percolates
int does_site_percolate(int x, int y) {
    // Check if the site is open
    if (!is_open(x, y)) {
        return 0;
    }

    // Check if the site is on the top or bottom row
    if (x == 0 || x == GRID_WIDTH - 1) {
        return 1;
    }

    // Recursively check the cells below and to the left and right
    return does_site_percolate(x - 1, y) || does_site_percolate(x + 1, y) || does_site_percolate(x, y - 1) || does_site_percolate(x, y + 1);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the grid
    initialize_grid();

    // Print the grid
    print_grid();

    // Check if the site at (0, 0) percolates
    int does_percolate = does_site_percolate(0, 0);

    // Print the result
    printf("Does the site at (0, 0) percolate? %s\n", does_percolate ? "Yes" : "No");

    return 0;
}