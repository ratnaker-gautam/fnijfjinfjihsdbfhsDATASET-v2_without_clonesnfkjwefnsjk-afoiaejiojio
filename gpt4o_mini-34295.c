//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 9
#define COL 10

// Structure for a point in the grid
typedef struct {
    int x;
    int y;
} Point;

// Function to check if a cell is valid
bool isValid(int grid[ROW][COL], int visited[ROW][COL], int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && grid[row][col] == 0 && !visited[row][col]);
}

// Recursive function for Pathfinding using Depth First Search (DFS)
bool DFS(int grid[ROW][COL], int visited[ROW][COL], int x, int y, Point destination) {
    // Check for destination reached
    if (x == destination.x && y == destination.y) {
        return true;
    }

    // Mark the cell as visited
    visited[x][y] = true;

    // Explore all possible directions
    int rowDir[] = { -1, 1, 0, 0 };
    int colDir[] = { 0, 0, -1, 1 };

    // Explore all adjacent cells
    for (int i = 0; i < 4; i++) {
        int nextX = x + rowDir[i];
        int nextY = y + colDir[i];

        // If the next cell is valid and not yet visited
        if (isValid(grid, visited, nextX, nextY)) {
            if (DFS(grid, visited, nextX, nextY, destination)) {
                return true;
            }
        }
    }

    // Backtrack and unmark the cell as visited
    visited[x][y] = false;
    return false;
}

// Function to initialize the visited array
void initializeVisitedArray(int visited[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            visited[i][j] = false;
        }
    }
}

// Main function
int main() {
    // Define a grid: 0 represents a valid cell, 1 represents an obstacle
    int grid[ROW][COL] = {
        {0, 0, 1, 0, 0, 0, 1, 0, 1, 0},
        {1, 1, 1, 0, 1, 1, 1, 0, 1, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 0, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    Point start = {0, 0};       // Starting point
    Point destination = {8, 9}; // Destination point

    // Declare and initialize the visited array
    int visited[ROW][COL];
    initializeVisitedArray(visited);

    // Perform DFS to find a path
    if (DFS(grid, visited, start.x, start.y, destination)) {
        printf("Path found from (%d, %d) to (%d, %d)\n", start.x, start.y, destination.x, destination.y);
    } else {
        printf("No path exists from (%d, %d) to (%d, %d)\n", start.x, start.y, destination.x, destination.y);
    }

    return 0;
}