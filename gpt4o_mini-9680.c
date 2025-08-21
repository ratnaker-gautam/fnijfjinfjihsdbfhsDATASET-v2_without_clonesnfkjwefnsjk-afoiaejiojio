//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5 // Define the size of the grid

// Structure to hold the point coordinates
typedef struct {
    int x;
    int y;
} Point;

// Function to check if a cell is valid
bool isValid(int grid[N][N], int visited[N][N], int row, int col) {
    return (row >= 0) && (row < N) && (col >= 0) && (col < N) && 
           (grid[row][col] == 0 && !visited[row][col]);
}

// Function to print the path
void printPath(Point path[], int pathIndex) {
    printf("Path: ");
    for (int i = 0; i <= pathIndex; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

// Recursively finds path using backtracking
bool findPathUtil(int grid[N][N], int visited[N][N], Point path[], int x, int y, int pathIndex) {
    // Base case: If we reach the bottom right corner
    if (x == N - 1 && y == N - 1) {
        path[pathIndex].x = x;
        path[pathIndex].y = y;
        printPath(path, pathIndex);
        return true;
    }

    // Check if current cell is valid
    if (isValid(grid, visited, x, y)) {
        // Mark cell as visited
        visited[x][y] = 1;
        path[pathIndex].x = x;
        path[pathIndex].y = y;

        // Move forward in x direction
        if (findPathUtil(grid, visited, path, x + 1, y, pathIndex + 1)) {
            return true;
        }

        // Move down in y direction
        if (findPathUtil(grid, visited, path, x, y + 1, pathIndex + 1)) {
            return true;
        }

        // Backtrack: Unmark this cell as visited
        visited[x][y] = 0;
    }
    return false;
}

// Function to find path using backtracking
void findPath(int grid[N][N]) {
    int visited[N][N];
    Point path[N * N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            visited[i][j] = 0; // Initialize visited cells
        }
    }
    if (!findPathUtil(grid, visited, path, 0, 0, 0)) {
        printf("No path exists\n");
    }
}

int main() {
    // Example grid: 0's represent walkable paths and 1's represent obstacles
    int grid[N][N] = {
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 1},
        {1, 0, 0, 0, 1},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 1, 0}
    };

    printf("Finding path in the grid:\n");
    findPath(grid);

    return 0;
}