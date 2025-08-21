//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define OPEN 1
#define BLOCKED 0

// Function prototypes
void initializeGrid(int grid[GRID_SIZE][GRID_SIZE]);
void displayGrid(int grid[GRID_SIZE][GRID_SIZE]);
void percolate(int grid[GRID_SIZE][GRID_SIZE]);
int dfs(int grid[GRID_SIZE][GRID_SIZE], int x, int y, int visited[GRID_SIZE][GRID_SIZE]);

int main() {
    int grid[GRID_SIZE][GRID_SIZE];
    
    // Initialize random number generator
    srand(time(NULL));
    
    // Initialize the grid
    initializeGrid(grid);
    
    // Display the initial state of the grid
    printf("Initial Grid:\n");
    displayGrid(grid);
    
    // Start percolation
    printf("Percolating...\n");
    percolate(grid);
    
    // Display the final state of the grid
    printf("Final Grid After Percolation:\n");
    displayGrid(grid);
    
    return 0;
}

// Function to initialize the grid with random open/blocked sites
void initializeGrid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2; // Randomly assign OPEN or BLOCKED
        }
    }
}

// Function to display the grid
void displayGrid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if the fluid percolates from the top to the bottom
void percolate(int grid[GRID_SIZE][GRID_SIZE]) {
    int visited[GRID_SIZE][GRID_SIZE] = {0}; // To mark visited sites
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[0][i] == OPEN && !visited[0][i]) {
            dfs(grid, 0, i, visited);
        }
    }
}

// Depth First Search to explore reachable open sites from the top row
int dfs(int grid[GRID_SIZE][GRID_SIZE], int x, int y, int visited[GRID_SIZE][GRID_SIZE]) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE || visited[x][y] || grid[x][y] == BLOCKED) {
        return 0;
    }

    visited[x][y] = 1; // Mark this site as visited

    // If we reach the last row, we found a percolation path!
    if (x == GRID_SIZE - 1) {
        printf("Percolation found from (0, %d) to (8)\n", y);
        return 1; // Found a percolation path
    }

    // Explore neighboring sites
    int result = 0;
    result |= dfs(grid, x + 1, y, visited); // Down
    result |= dfs(grid, x - 1, y, visited); // Up
    result |= dfs(grid, x, y + 1, visited); // Right
    result |= dfs(grid, x, y - 1, visited); // Left
    
    return result; // Return success if a percolation path is found
}