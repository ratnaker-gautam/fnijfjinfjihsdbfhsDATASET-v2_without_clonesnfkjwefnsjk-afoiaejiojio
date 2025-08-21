//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Grid dimensions
#define WIDTH 10
#define HEIGHT 10

// Probability of a site being open
#define P 0.5

// Initialize the grid
void init_grid(bool grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() < P * RAND_MAX);
        }
    }
}

// Print the grid
void print_grid(bool grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j] ? '#' : '.');
        }
        printf("\n");
    }
}

// Check if a site is open
bool is_open(bool grid[HEIGHT][WIDTH], int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x]);
}

// Perform a depth-first search starting from the given site
void dfs(bool grid[HEIGHT][WIDTH], int x, int y) {
    if (!is_open(grid, x, y)) {
        return;
    }

    // Mark the site as visited
    grid[y][x] = false;

    // Recursively explore all adjacent sites
    dfs(grid, x - 1, y);
    dfs(grid, x + 1, y);
    dfs(grid, x, y - 1);
    dfs(grid, x, y + 1);
}

// Check if the grid percolates
bool percolates(bool grid[HEIGHT][WIDTH]) {
    // First, mark all sites in the top row as visited
    for (int i = 0; i < WIDTH; i++) {
        dfs(grid, i, 0);
    }

    // Then, check if any sites in the bottom row are marked as visited
    for (int i = 0; i < WIDTH; i++) {
        if (grid[HEIGHT - 1][i]) {
            return true;
        }
    }

    return false;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    bool grid[HEIGHT][WIDTH];
    init_grid(grid);

    // Print the grid
    print_grid(grid);

    // Check if the grid percolates
    bool does_percolate = percolates(grid);

    // Print the result
    printf("Does the grid percolate? %s\n", does_percolate ? "Yes" : "No");

    return 0;
}