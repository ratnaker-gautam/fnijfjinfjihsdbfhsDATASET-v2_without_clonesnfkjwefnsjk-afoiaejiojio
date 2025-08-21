//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10  // Size of the Percolation grid
#define OPEN 1        // State representing an open site
#define BLOCKED 0     // State representing a blocked site

// Function to initialize the grid
void initializeGrid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = BLOCKED; // Initialize all sites as blocked
        }
    }
}

// Function to randomly open sites in the grid
void randomOpenSites(int grid[GRID_SIZE][GRID_SIZE], float openProbability) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if ((rand() / (float)RAND_MAX) < openProbability) {
                grid[i][j] = OPEN; // Randomly make sites open based on probability
            }
        }
    }
}

// Function to print the grid
void printGrid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if there is percolation
int percolates(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (grid[0][j] == OPEN) {
            // Start DFS from the top row
            if (depthFirstSearch(grid, 0, j)) {
                return 1; // Found a path to the bottom
            }
        }
    }
    return 0; // No path found
}

// Depth First Search to find a path from top to bottom
int depthFirstSearch(int grid[GRID_SIZE][GRID_SIZE], int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE || grid[x][y] == BLOCKED) {
        return 0; // Out of bounds or blocked
    }
    if (x == GRID_SIZE - 1) {
        return 1; // Reached the bottom row
    }
    
    // Mark the site as visited
    grid[x][y] = BLOCKED;

    // Check the four directions (up, down, left, right)
    int up = depthFirstSearch(grid, x - 1, y);
    int down = depthFirstSearch(grid, x + 1, y);
    int left = depthFirstSearch(grid, x, y - 1);
    int right = depthFirstSearch(grid, x, y + 1);
    
    // Restore the site back to OPEN for potentially other paths
    grid[x][y] = OPEN;

    return up || down || left || right; // Return true if any direction leads to the bottom
}

// Main function to run the Percolation simulator
int main() {
    srand(time(NULL)); // Seed random number generator

    int grid[GRID_SIZE][GRID_SIZE];
    float openProbability = 0.5; // Probability for a site to be open

    initializeGrid(grid);
    randomOpenSites(grid, openProbability);

    printf("Percolation Grid:\n");
    printGrid(grid);

    if (percolates(grid)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}