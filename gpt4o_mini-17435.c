//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 10

// Structure to represent a cell in the grid
typedef struct {
    int x, y;
} Cell;

// Function prototypes
void printGrid(int grid[MAX][MAX], int n);
bool isSafe(int grid[MAX][MAX], int x, int y, bool visited[MAX][MAX], int n);
bool findPath(int grid[MAX][MAX], Cell start, Cell end, bool visited[MAX][MAX], int n);

// Directions for moving in the grid (right, down, left, up)
int rowMoves[] = {0, 1, 0, -1};
int colMoves[] = {1, 0, -1, 0};

int main() {
    int grid[MAX][MAX] = {
        { 0, 0, 1, 0, 0 },
        { 0, 0, 1, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 1, 1, 1, 1, 0 },
        { 0, 0, 0, 0, 0 }
    };

    Cell start = {0, 0}; // Start at the top left corner
    Cell end = {4, 4};   // Target is the bottom right corner
    bool visited[MAX][MAX] = {false}; // Initialize visited array

    printf("Grid pathfinding:\n");
    printGrid(grid, MAX);

    if (findPath(grid, start, end, visited, MAX)) {
        printf("Path found from (%d, %d) to (%d, %d).\n", start.x, start.y, end.x, end.y);
    } else {
        printf("No path exists from (%d, %d) to (%d, %d).\n", start.x, start.y, end.x, end.y);
    }

    return 0;
}

// Print the grid
void printGrid(int grid[MAX][MAX], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Check if the cell is safe to move to
bool isSafe(int grid[MAX][MAX], int x, int y, bool visited[MAX][MAX], int n) {
    return (x >= 0 && x < n && y >= 0 && y < n && 
            grid[x][y] == 0 && !visited[x][y]);
}

// Function to find the path using DFS
bool findPath(int grid[MAX][MAX], Cell start, Cell end, bool visited[MAX][MAX], int n) {
    // If we reached the destination
    if (start.x == end.x && start.y == end.y) {
        return true;
    }

    // Mark the cell as visited
    visited[start.x][start.y] = true;

    // Explore all directions
    for (int dir = 0; dir < 4; dir++) {
        int newX = start.x + rowMoves[dir];
        int newY = start.y + colMoves[dir];

        // If the move is safe and not visited, then proceed
        if (isSafe(grid, newX, newY, visited, n)) {
            if (findPath(grid, (Cell){newX, newY}, end, visited, n)) {
                return true;
            }
        }
    }

    // Backtrack if not able to find a path
    visited[start.x][start.y] = false;
    return false;
}