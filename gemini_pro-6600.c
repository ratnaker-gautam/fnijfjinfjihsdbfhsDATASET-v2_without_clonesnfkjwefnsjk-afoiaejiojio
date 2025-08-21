//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define P_THRESHOLD 0.5

// Define the grid
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the grid
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

// Open a cell at a given coordinate
void open_cell(int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return;
    }
    grid[x][y] = 1;
}

// Check if a cell is open
int is_open(int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return 0;
    }
    return grid[x][y];
}

// Check if a cell is part of a cluster that percolates
int percolates(int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) {
        return 0;
    }

    // Check if the cell is open
    if (!is_open(x, y)) {
        return 0;
    }

    // Check if the cell is part of a cluster that percolates
    if (x == 0 || y == 0 || x == GRID_SIZE - 1 || y == GRID_SIZE - 1) {
        return 1;
    }

    // Check if the cell is connected to a cluster that percolates
    if (percolates(x - 1, y) || percolates(x + 1, y) || percolates(x, y - 1) || percolates(x, y + 1)) {
        return 1;
    }

    // Otherwise, the cell is not part of a cluster that percolates
    return 0;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    init_grid();

    // Open cells randomly
    for (int i = 0; i < GRID_SIZE * GRID_SIZE * P_THRESHOLD; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        open_cell(x, y);
    }

    // Check if the grid percolates
    int percolates_flag = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        if (percolates(i, 0)) {
            percolates_flag = 1;
            break;
        }
    }

    // Print the results
    printf("Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    printf("Percolates: %d\n", percolates_flag);

    return 0;
}