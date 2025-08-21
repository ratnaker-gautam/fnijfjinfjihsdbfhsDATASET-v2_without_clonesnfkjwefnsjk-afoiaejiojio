//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define ROW 5
#define COL 5

// Function to print the grid
void printGrid(int grid[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (grid[i][j] == 1)
                printf("# "); // Obstacle
            else
                printf(". "); // Free path
        }
        printf("\n");
    }
}

// Check if the cell is valid (within bounds and not an obstacle)
int isSafe(int grid[ROW][COL], int x, int y) {
    return (x >= 0) && (x < ROW) && (y >= 0) && (y < COL) && (grid[x][y] == 0);
}

// Recursive function to find the path
int findPath(int grid[ROW][COL], int x, int y, int destX, int destY) {
    // Base case: if the current position is the destination
    if (x == destX && y == destY) {
        printf("Reached destination at (%d, %d)\n", x, y);
        return 1;
    }

    // Check if it's safe to move to the current position
    if (isSafe(grid, x, y)) {
        // Mark the cell as part of the path
        grid[x][y] = -1;

        // Move in all four possible directions: down, up, right, left
        if (findPath(grid, x + 1, y, destX, destY) || 
            findPath(grid, x - 1, y, destX, destY) || 
            findPath(grid, x, y + 1, destX, destY) || 
            findPath(grid, x, y - 1, destX, destY)) {
            return 1; // If path is found
        }

        // Backtrack: unmark the cell
        grid[x][y] = 0;
    }
    
    return 0; // No path found
}

// Main function
int main() {
    // Initialize grid with obstacles (1 represents an obstacle)
    int grid[ROW][COL] = { 
        {0, 0, 1, 0, 0}, 
        {0, 1, 0, 1, 0}, 
        {0, 0, 0, 0, 0}, 
        {0, 1, 1, 1, 0}, 
        {0, 0, 0, 0, 0} 
    };

    int startX = 0, startY = 0; // Start position
    int destX = 4, destY = 4; // Destination position

    printf("Grid:\n");
    printGrid(grid);

    printf("\nFinding path from (%d, %d) to (%d, %d):\n", startX, startY, destX, destY);
    if (!findPath(grid, startX, startY, destX, destY)) {
        printf("No path found from (%d, %d) to (%d, %d)\n", startX, startY, destX, destY);
    }

    return 0;
}