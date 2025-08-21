//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20

// Generate a random grid of open and closed cells
int grid[GRID_SIZE][GRID_SIZE];
void generate_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Print the grid to the console
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Check if a cell is open
int is_open(int x, int y) {
    return grid[x][y] == 1;
}

// Check if a cell is within the grid bounds
int is_in_bounds(int x, int y) {
    return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE;
}

// Perform a depth-first search to find all open cells connected to a given cell
void dfs(int x, int y) {
    // Check if the cell is open and within the grid bounds
    if (!is_open(x, y) || !is_in_bounds(x, y)) {
        return;
    }

    // Mark the cell as visited
    grid[x][y] = 0;

    // Recursively visit all adjacent cells
    dfs(x + 1, y);
    dfs(x - 1, y);
    dfs(x, y + 1);
    dfs(x, y - 1);
}

// Check if the grid percolates
int does_percolate() {
    // Start a DFS from the top row of the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        if (is_open(0, i)) {
            dfs(0, i);
        }
    }

    // Check if any open cells were found on the bottom row of the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        if (is_open(GRID_SIZE - 1, i)) {
            return 1;
        }
    }

    return 0;
}

int main() {
    // Seed the random number generator
    srand(time(0));

    // Generate a random grid
    generate_grid();

    // Print the grid to the console
    printf("Grid:\n");
    print_grid();

    // Check if the grid percolates
    int percolates = does_percolate();

    // Print the result
    if (percolates) {
        printf("The grid percolates!\n");
    } else {
        printf("The grid does not percolate.\n");
    }

    return 0;
}