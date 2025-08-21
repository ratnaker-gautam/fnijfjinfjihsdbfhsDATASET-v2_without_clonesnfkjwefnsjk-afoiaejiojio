//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10 // Size of the grid
#define OPEN 1
#define BLOCKED 0

// Function prototypes
void initializeGrid(int grid[SIZE][SIZE]);
void printGrid(int grid[SIZE][SIZE]);
void openCell(int grid[SIZE][SIZE], int x, int y);
int isOpen(int grid[SIZE][SIZE], int x, int y);
int percolates(int grid[SIZE][SIZE]);

int main() {
    int grid[SIZE][SIZE];
    srand(time(NULL));
    initializeGrid(grid);
    
    printf("Initial Grid:\n");
    printGrid(grid);
    
    // Simulate opening random cells
    for (int i = 0; i < 20; i++) { // Randomly open 20 cells
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        openCell(grid, x, y);
    }
    
    printf("Grid After Opening Random Cells:\n");
    printGrid(grid);
    
    // Check if the system percolates
    if (percolates(grid)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }
    
    return 0;
}

// Initializes the grid with blocked cells
void initializeGrid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = BLOCKED;
        }
    }
}

// Prints the grid to the console
void printGrid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == OPEN)
                printf("O ");
            else
                printf("X ");
        }
        printf("\n");
    }
}

// Opens a cell at (x, y) if it's blocked
void openCell(int grid[SIZE][SIZE], int x, int y) {
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
        grid[x][y] = OPEN;
    }
}

// Checks if the specified cell is open
int isOpen(int grid[SIZE][SIZE], int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return 0; // out of bounds
    }
    return grid[x][y] == OPEN;
}

// Depth-first search to check for percolation
int dfs(int grid[SIZE][SIZE], int x, int y, int visited[SIZE][SIZE]) {
    if (x == SIZE - 1) {
        return 1; // Reached the last row
    }
    
    if (!isOpen(grid, x, y) || visited[x][y]) {
        return 0; // Not open or already visited
    }
    
    visited[x][y] = 1; // Mark this cell as visited
    
    // Check all four directions
    return dfs(grid, x + 1, y, visited) || // Down
           dfs(grid, x - 1, y, visited) || // Up
           dfs(grid, x, y + 1, visited) || // Right
           dfs(grid, x, y - 1, visited);   // Left
}

// Checks if there is a percolating path from top to bottom
int percolates(int grid[SIZE][SIZE]) {
    int visited[SIZE][SIZE] = {0}; // Mark all cells as unvisited
    for (int j = 0; j < SIZE; j++) {
        if (isOpen(grid, 0, j) && dfs(grid, 0, j, visited)) {
            return 1; // Found a path
        }
    }
    return 0; // No path found
}