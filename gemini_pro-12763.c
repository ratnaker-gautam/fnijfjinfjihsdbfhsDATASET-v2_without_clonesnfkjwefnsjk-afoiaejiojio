//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define GRID_WIDTH 20
#define GRID_HEIGHT 20
#define PERCENT_OPEN 0.5

// Grid of cells
int grid[GRID_WIDTH][GRID_HEIGHT];

// Function to initialize the grid
void initGrid() {
    // Seed the random number generator
    srand(time(NULL));

    // Loop through each cell and randomly open or close it
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            grid[i][j] = (rand() % 100) < (PERCENT_OPEN * 100) ? 1 : 0;
        }
    }
}

// Function to print the grid
void printGrid() {
    // Loop through each cell and print its value
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell is open
int isOpen(int x, int y) {
    // Check if the cell is within the bounds of the grid
    if (x < 0 || x >= GRID_WIDTH || y < 0 || y >= GRID_HEIGHT) {
        return 0;
    }

    // Check if the cell is open
    return grid[x][y] == 1;
}

// Function to check if a cell is part of a percolating path
int isPercolating(int x, int y) {
    // Check if the cell is open
    if (!isOpen(x, y)) {
        return 0;
    }

    // Check if the cell is at the bottom of the grid
    if (y == GRID_HEIGHT - 1) {
        return 1;
    }

    // Recursively check if the cell above, below, left, or right is part of a percolating path
    return isPercolating(x, y + 1) || isPercolating(x, y - 1) || isPercolating(x - 1, y) || isPercolating(x + 1, y);
}

// Main function
int main() {
    // Initialize the grid
    initGrid();

    // Print the grid
    printGrid();

    // Check if the grid percolates
    int percolates = isPercolating(GRID_WIDTH / 2, 0);

    // Print the result
    printf("The grid %s percolate.\n", percolates ? "does" : "does not");

    return 0;
}