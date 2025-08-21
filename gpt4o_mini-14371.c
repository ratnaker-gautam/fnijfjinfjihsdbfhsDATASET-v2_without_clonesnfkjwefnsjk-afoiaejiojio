//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define OPEN 1
#define BLOCKED 0

void initializeGrid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++)
        for (int j = 0; j < GRID_SIZE; j++)
            grid[i][j] = BLOCKED; // Start with a completely blocked grid
}

void displayGrid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == OPEN) {
                printf(" ~ "); // Open site (water can flow through)
            } else {
                printf(" # "); // Blocked site
            }
        }
        printf("\n");
    }
}

void openRandomSites(int grid[GRID_SIZE][GRID_SIZE], int numSites) {
    int count = 0;
    while (count < numSites) {
        int row = rand() % GRID_SIZE;
        int col = rand() % GRID_SIZE;
        if (grid[row][col] == BLOCKED) {
            grid[row][col] = OPEN;
            count++;
        }
    }
}

int isValid(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

int canPercolate(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int col = 0; col < GRID_SIZE; col++) {
        if (grid[0][col] == OPEN) {
            if (dfs(grid, 0, col)) {
                return 1; // Percolates!
            }
        }
    }
    return 0; // Does not percolate
}

int dfs(int grid[GRID_SIZE][GRID_SIZE], int x, int y) {
    if (x == GRID_SIZE - 1) return 1; // Reached the bottom
    if (!isValid(x, y) || grid[x][y] == BLOCKED) return 0;

    grid[x][y] = BLOCKED; // Mark as visited to prevent loops

    // Explore neighbors (down, up, right, left)
    if (dfs(grid, x + 1, y)) return 1; // Down
    if (dfs(grid, x - 1, y)) return 1; // Up
    if (dfs(grid, x, y + 1)) return 1; // Right
    if (dfs(grid, x, y - 1)) return 1; // Left

    return 0; // No path found
}

int main() {
    srand(time(NULL)); // Seed random number generator

    int grid[GRID_SIZE][GRID_SIZE];
    initializeGrid(grid);

    int numOpenSites = (GRID_SIZE * GRID_SIZE) / 4; // Open 25% of the grid
    openRandomSites(grid, numOpenSites);

    printf("Grid Representation (Open site: ~, Blocked site: #):\n");
    displayGrid(grid);

    if (canPercolate(grid)) {
        printf("\nWater percolates through the grid!\n");
    } else {
        printf("\nWater does not percolate through the grid.\n");
    }

    return 0;
}