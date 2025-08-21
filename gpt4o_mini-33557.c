//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 9
#define COL 10

// Create a structure to define a point (x, y) in the grid
typedef struct {
    int x;
    int y;
} Point;

// Function to check if a cell is valid for movement
bool isValid(int grid[ROW][COL], int visited[ROW][COL], int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL) && (grid[row][col] == 0 && !visited[row][col]);
}

// Function to print the path taken
void printPath(Point path[], int pathIndex) {
    printf("Path:\n");
    for (int i = 0; i <= pathIndex; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

// Function to perform Depth First Search (DFS) for pathfinding
bool DFS(int grid[ROW][COL], int visited[ROW][COL], int x, int y, Point dest, Point path[], int pathIndex) {
    // If the destination is reached
    if (x == dest.x && y == dest.y) {
        path[pathIndex].x = x;
        path[pathIndex].y = y;
        printPath(path, pathIndex);
        return true;
    }

    // Check if current cell is valid
    if (isValid(grid, visited, x, y)) {
        // Mark the cell as visited
        visited[x][y] = true;
        path[pathIndex].x = x;
        path[pathIndex].y = y;
        
        // Perform DFS in all four directions
        if (DFS(grid, visited, x + 1, y, dest, path, pathIndex + 1) ||
            DFS(grid, visited, x - 1, y, dest, path, pathIndex + 1) ||
            DFS(grid, visited, x, y + 1, dest, path, pathIndex + 1) ||
            DFS(grid, visited, x, y - 1, dest, path, pathIndex + 1)) {
            return true;
        }

        // Backtrack
        visited[x][y] = false;
    }

    return false;
}

int main() {
    // Create a grid where 0 indicates free space and 1 indicates obstacles
    int grid[ROW][COL] = {
        {0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 1, 1},
        {1, 1, 1, 1, 0, 1, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    // Starting point
    Point start = {0, 0};
    // Destination point
    Point dest = {8, 9};

    // Initialize the visited array
    int visited[ROW][COL] = {false};
    Point path[ROW * COL]; // Store path
    
    // Perform DFS from start to destination
    if (DFS(grid, visited, start.x, start.y, dest, path, 0)) {
        printf("A path exists from (%d, %d) to (%d, %d).\n", start.x, start.y, dest.x, dest.y);
    } else {
        printf("No path exists from (%d, %d) to (%d, %d).\n", start.x, start.y, dest.x, dest.y);
    }

    return 0;
}