//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Grid dimensions
#define TRUE 1
#define FALSE 0

// Function prototypes
void printGrid(int grid[N][N]);
int isSafe(int grid[N][N], int visited[N][N], int x, int y);
int findPath(int grid[N][N], int visited[N][N], int x, int y, int destX, int destY);

int main() {
    int grid[N][N] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0}
    };
    
    int visited[N][N] = {0}; // Initialize visited grid
    int startX = 0, startY = 0; // Starting point
    int destX = 4, destY = 4; // Destination point
    
    printf("Grid:\n");
    printGrid(grid);

    if (findPath(grid, visited, startX, startY, destX, destY)) {
        printf("\nPath found from (%d, %d) to (%d, %d)\n", startX, startY, destX, destY);
    } else {
        printf("\nNo path found from (%d, %d) to (%d, %d)\n", startX, startY, destX, destY);
    }

    return 0;
}

// Function to print the grid
void printGrid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the next move is valid
int isSafe(int grid[N][N], int visited[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && grid[x][y] == 0 && !visited[x][y]);
}

// Recursive DFS function to find the path
int findPath(int grid[N][N], int visited[N][N], int x, int y, int destX, int destY) {
    // Base case: if the destination is reached
    if (x == destX && y == destY) {
        visited[x][y] = TRUE;
        return TRUE;
    }

    // Check if this cell is safe to visit
    if (isSafe(grid, visited, x, y)) {
        visited[x][y] = TRUE; // Mark as visited

        // Move in all four possible directions (up, down, left, right)
        if (findPath(grid, visited, x + 1, y, destX, destY)) return TRUE; // Down
        if (findPath(grid, visited, x - 1, y, destX, destY)) return TRUE; // Up
        if (findPath(grid, visited, x, y + 1, destX, destY)) return TRUE; // Right
        if (findPath(grid, visited, x, y - 1, destX, destY)) return TRUE; // Left

        // Backtrack: unmark this cell
        visited[x][y] = FALSE; 
    }

    return FALSE; // No path found from this cell
}