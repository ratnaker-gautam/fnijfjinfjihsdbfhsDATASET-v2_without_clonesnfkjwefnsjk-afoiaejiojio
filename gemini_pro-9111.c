//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Set the grid size.
#define GRID_SIZE 100

// Set the probability of a site being open.
#define P 0.5

// Create a grid of sites.
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid.
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (rand() < P * RAND_MAX);
        }
    }
}

// Print the grid.
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Check if a site is open.
int is_open(int i, int j) {
    return grid[i][j] == 1;
}

// Check if a site is occupied.
int is_occupied(int i, int j) {
    return grid[i][j] == 0;
}

// Check if a site is on the boundary.
int is_on_boundary(int i, int j) {
    return i == 0 || i == GRID_SIZE - 1 || j == 0 || j == GRID_SIZE - 1;
}

// Check if a site is connected to the top of the grid.
int is_connected_to_top(int i, int j) {
    if (i == 0) {
        return 1;
    } else {
        return is_open(i - 1, j) && is_connected_to_top(i - 1, j);
    }
}

// Check if a site is connected to the bottom of the grid.
int is_connected_to_bottom(int i, int j) {
    if (i == GRID_SIZE - 1) {
        return 1;
    } else {
        return is_open(i + 1, j) && is_connected_to_bottom(i + 1, j);
    }
}

// Check if a site is connected to the left of the grid.
int is_connected_to_left(int i, int j) {
    if (j == 0) {
        return 1;
    } else {
        return is_open(i, j - 1) && is_connected_to_left(i, j - 1);
    }
}

// Check if a site is connected to the right of the grid.
int is_connected_to_right(int i, int j) {
    if (j == GRID_SIZE - 1) {
        return 1;
    } else {
        return is_open(i, j + 1) && is_connected_to_right(i, j + 1);
    }
}

// Check if a site is connected to any of the boundaries.
int is_connected_to_boundary(int i, int j) {
    return is_connected_to_top(i, j) || is_connected_to_bottom(i, j) || is_connected_to_left(i, j) || is_connected_to_right(i, j);
}

// Check if the grid percolates.
int does_grid_percolate() {
    for (int i = 0; i < GRID_SIZE; i++) {
        if (is_connected_to_top(i, 0) && is_connected_to_bottom(i, GRID_SIZE - 1)) {
            return 1;
        }
    }
    return 0;
}

int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Initialize the grid.
    init_grid();

    // Print the grid.
    print_grid();

    // Check if the grid percolates.
    if (does_grid_percolate()) {
        printf("The grid percolates.\n");
    } else {
        printf("The grid does not percolate.\n");
    }

    return 0;
}