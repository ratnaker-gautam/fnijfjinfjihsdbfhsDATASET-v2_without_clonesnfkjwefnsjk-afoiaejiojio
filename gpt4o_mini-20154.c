//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10 // Size of grid
#define OPEN 1  // Open site
#define BLOCKED 0 // Blocked site

// Function prototypes
void initializeGrid(int grid[SIZE][SIZE]);
void printGrid(int grid[SIZE][SIZE]);
void openSite(int grid[SIZE][SIZE], int row, int col);
int checkPercolation(int grid[SIZE][SIZE]);

// Main program
int main() {
    int grid[SIZE][SIZE];
    srand(time(NULL)); // Seed for randomness
    initializeGrid(grid);
    printf("Initial Grid:\n");
    printGrid(grid);

    // Randomly open sites
    for (int i = 0; i < SIZE * SIZE; i++) {
        int row = rand() % SIZE;
        int col = rand() % SIZE;
        openSite(grid, row, col);
        printf("Opened site (%d, %d)\n", row, col);
        printGrid(grid);

        if (checkPercolation(grid)) {
            printf("YES! The system percolates!\n");
            break;
        }
    }

    return 0;
}

// Function to initialize the grid to all blocked sites
void initializeGrid(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            grid[row][col] = BLOCKED;
        }
    }
}

// Function to print the grid
void printGrid(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to open a site in the grid
void openSite(int grid[SIZE][SIZE], int row, int col) {
    // If the site is within bounds and blocked, open it
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE) {
        if (grid[row][col] == BLOCKED) {
            grid[row][col] = OPEN;
        }
    }
}

// Function to check if the system percolates
int checkPercolation(int grid[SIZE][SIZE]) {
    // Check if there is a path from top to bottom
    for (int col = 0; col < SIZE; col++) {
        if (grid[0][col] == OPEN) {
            // Start a depth-first search
            int visited[SIZE][SIZE] = {0};
            if (depthFirstSearch(grid, 0, col, visited)) {
                return 1; // System percolates
            }
        }
    }
    return 0; // System does not percolate
}

// Helper function for depth-first search
int depthFirstSearch(int grid[SIZE][SIZE], int row, int col, int visited[SIZE][SIZE]) {
    // If out of bounds or already visited or blocked
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) return 0;
    if (visited[row][col] == 1 || grid[row][col] == BLOCKED) return 0;
    
    // Mark this site as visited
    visited[row][col] = 1;

    // If we reached the bottom row, return success
    if (row == SIZE - 1) return 1;

    // Explore adjacent sites (up, down, left, right)
    return (depthFirstSearch(grid, row - 1, col, visited) || 
            depthFirstSearch(grid, row + 1, col, visited) || 
            depthFirstSearch(grid, row, col - 1, visited) || 
            depthFirstSearch(grid, row, col + 1, visited));
}