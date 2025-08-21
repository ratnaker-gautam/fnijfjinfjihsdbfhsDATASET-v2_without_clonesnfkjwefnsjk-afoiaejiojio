//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10 // Size of the grid

// Structure to represent a cell
typedef struct {
    int x, y;
} Cell;

// Function prototypes
void printGrid(int grid[N][N], bool path[N][N]);
bool isSafe(int grid[N][N], int x, int y);
bool findPath(int grid[N][N], int x, int y, bool path[N][N]);

int main() {
    // Example grid
    int grid[N][N] = {
        { 1, 0, 0, 1, 1, 0, 0, 1, 1, 1 },
        { 1, 1, 0, 1, 0, 0, 0, 0, 0, 1 },
        { 0, 0, 0, 1, 1, 0, 1, 1, 1, 1 },
        { 1, 1, 1, 1, 0, 1, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 1, 1, 1, 1, 0, 1 },
        { 1, 1, 1, 0, 0, 0, 1, 1, 0, 1 },
        { 0, 0, 1, 1, 1, 0, 0, 0, 0, 1 },
        { 1, 1, 1, 1, 0, 1, 1, 0, 1, 0 },
        { 1, 0, 0, 0, 0, 0, 1, 1, 1, 1 },
        { 1, 1, 1, 1, 0, 1, 0, 0, 0, 1 }
    };

    // Create a boolean array to keep track of the path
    bool path[N][N] = { false };

    // Start at the top left corner and try to find a path to the bottom right corner
    if (findPath(grid, 0, 0, path)) {
        printf("Path found:\n");
        printGrid(grid, path);
    } else {
        printf("No path exists.\n");
    }

    return 0;
}

// Function to print the grid with the path
void printGrid(int grid[N][N], bool path[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (path[i][j]) {
                printf(" * "); // Print path as *
            } else {
                printf(" %d ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to check if a move is valid
bool isSafe(int grid[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && grid[x][y] == 1);
}

// Recursive function to find the path
bool findPath(int grid[N][N], int x, int y, bool path[N][N]) {
    // Check if we have reached the destination
    if (x == N - 1 && y == N - 1) {
        path[x][y] = true; // Mark the path
        return true;
    }
    
    // Check if the cell is valid and if the move can be made
    if (isSafe(grid, x, y)) {
        // Mark the cell as part of the path
        path[x][y] = true;

        // Move down
        if (findPath(grid, x + 1, y, path)) {
            return true;
        }
        // Move right
        if (findPath(grid, x, y + 1, path)) {
            return true;
        }
        // Move up
        if (findPath(grid, x - 1, y, path)) {
            return true;
        }
        // Move left
        if (findPath(grid, x, y - 1, path)) {
            return true;
        }

        // If no move is possible, backtrack
        path[x][y] = false;
    }

    return false;
}