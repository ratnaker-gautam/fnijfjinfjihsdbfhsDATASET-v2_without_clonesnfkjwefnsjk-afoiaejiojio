//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define OPEN 1
#define BLOCKED 0
#define PERMEABLE '*'
#define BLOCK '*'
#define EMPTY ' '
#define PERCOLATION_HEIGHT 4

void initializeGrid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2; // Randomly assign open or blocked
        }
    }
}

void printGrid(int grid[GRID_SIZE][GRID_SIZE]) {
    printf("\nPercolation Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == OPEN) {
                putchar(PERMEABLE);
            } else {
                putchar(BLOCK);
            }
        }
        printf("\n");
    }
    printf("\n");
}

int percolationCheck(int grid[GRID_SIZE][GRID_SIZE], int visited[GRID_SIZE][GRID_SIZE], int x, int y) {
    // check bounds
    if (x < 0 || y < 0 || x >= GRID_SIZE || y >= GRID_SIZE) return 0;
    if (grid[x][y] == BLOCKED || visited[x][y]) return 0;

    visited[x][y] = 1; // mark as visited

    // Check if we reached the last row
    if (x == GRID_SIZE - 1) {
        return 1; // Indicates percolation
    }

    // Move in all four directions
    return percolationCheck(grid, visited, x + 1, y) || // down
           percolationCheck(grid, visited, x - 1, y) || // up
           percolationCheck(grid, visited, x, y + 1) || // right
           percolationCheck(grid, visited, x, y - 1);   // left
}

int checkPercolation(int grid[GRID_SIZE][GRID_SIZE]) {
    int visited[GRID_SIZE][GRID_SIZE] = {0}; // Reset visited array

    for (int j = 0; j < GRID_SIZE; j++) {
        if (grid[0][j] == OPEN && !visited[0][j]) {
            if (percolationCheck(grid, visited, 0, j)) {
                return 1; // Found a percolating path
            }
        }
    }
    return 0; // No percolating path
}

void simulatePercolation(int grid[GRID_SIZE][GRID_SIZE]) {
    printf("\nSimulating Percolation...\n");
    if (checkPercolation(grid)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    int grid[GRID_SIZE][GRID_SIZE];

    initializeGrid(grid);
    printGrid(grid);
    simulatePercolation(grid);

    return 0;
}