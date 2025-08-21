//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 20

// Define the probability of a site being open
#define P_OPEN 0.5

// Define the number of simulations to run
#define NUM_SIMULATIONS 1000

// Create a grid of sites
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (rand() < (RAND_MAX * P_OPEN)) ? 1 : 0;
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

// Check if a site is open
int is_open(int i, int j) {
    return grid[i][j] == 1;
}

// Check if a site is on the top row
int is_on_top_row(int i) {
    return i == 0;
}

// Check if a site is on the bottom row
int is_on_bottom_row(int i) {
    return i == GRID_SIZE - 1;
}

// Check if a site is on the left edge
int is_on_left_edge(int j) {
    return j == 0;
}

// Check if a site is on the right edge
int is_on_right_edge(int j) {
    return j == GRID_SIZE - 1;
}

// Check if a site is on the edge
int is_on_edge(int i, int j) {
    return is_on_top_row(i) || is_on_bottom_row(i) || is_on_left_edge(j) || is_on_right_edge(j);
}

// Check if a site is percolating
int is_percolating(int i, int j) {
    if (is_on_top_row(i)) {
        return is_open(i, j);
    } else if (is_on_bottom_row(i)) {
        return is_open(i, j) && is_percolating(i - 1, j);
    } else if (is_on_left_edge(j)) {
        return is_open(i, j) && is_percolating(i, j + 1);
    } else if (is_on_right_edge(j)) {
        return is_open(i, j) && is_percolating(i, j - 1);
    } else {
        return is_open(i, j) && (is_percolating(i - 1, j) || is_percolating(i, j + 1) || is_percolating(i, j - 1));
    }
}

// Calculate the fraction of percolating sites
double calculate_percolation_fraction() {
    int num_percolating = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (is_percolating(i, j)) {
                num_percolating++;
            }
        }
    }
    return (double)num_percolating / (GRID_SIZE * GRID_SIZE);
}

// Run a percolation simulation
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    init_grid();

    // Calculate the fraction of percolating sites
    double percolation_fraction = calculate_percolation_fraction();

    // Print the results
    printf("Percolation fraction: %.2f\n", percolation_fraction);

    return 0;
}