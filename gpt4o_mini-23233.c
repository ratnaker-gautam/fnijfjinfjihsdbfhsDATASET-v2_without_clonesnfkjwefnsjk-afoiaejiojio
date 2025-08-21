//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 9
#define COL 10

// Structure to represent a cell in the grid
typedef struct {
    int x, y;
} Cell;

// A utility function to check if a cell is valid
bool isValid(int row, int col, int grid[ROW][COL], bool visited[ROW][COL]) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL) &&
           (grid[row][col] == 0 && !visited[row][col]);
}

// A utility function to check if the destination has been reached
bool isDestination(Cell cell, Cell dest) {
    return (cell.x == dest.x && cell.y == dest.y);
}

// A function to print the path found
void printPath(Cell path[], int pathLength) {
    printf("Path: ");
    for (int i = 0; i < pathLength; i++) {
        printf("->(%d,%d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

// Function to perform the Pathfinding using Depth First Search
bool dfs(int grid[ROW][COL], Cell src, Cell dest, bool visited[ROW][COL], Cell path[], int *pathIndex) {
    visited[src.x][src.y] = true;
    path[*pathIndex] = src;
    (*pathIndex)++;

    // If the destination is reached, print the path
    if (isDestination(src, dest)) {
        printPath(path, *pathIndex);
        return true;
    }

    // Movement offsets for up, down, left, right, diagonal
    int rowOffsets[] = {-1, 1, 0, 0};
    int colOffsets[] = {0, 0, -1, 1};

    for (int i = 0; i < 4; i++) {
        int newRow = src.x + rowOffsets[i];
        int newCol = src.y + colOffsets[i];

        if (isValid(newRow, newCol, grid, visited)) {
            if (dfs(grid, (Cell){newRow, newCol}, dest, visited, path, pathIndex)) {
                return true;
            }
        }
    }

    // Backtrack
    (*pathIndex)--;
    visited[src.x][src.y] = false;
    return false;
}

int main() {
    // Create a grid for the pathfinding
    int grid[ROW][COL] =
        { {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
          {0, 1, 1, 1, 0, 0, 1, 1, 1, 0},
          {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
          {0, 1, 1, 1, 1, 1, 1, 0, 0, 0},
          {0, 0, 0, 0, 0, 0, 1, 1, 1, 0},
          {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
          {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
          {1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
          {0, 0, 0, 0, 0, 0, 0, 1, 0, 0} };

    Cell src = {0, 0}; // Starting point
    Cell dest = {8, 9}; // Destination point

    bool visited[ROW][COL];
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            visited[i][j] = false;
        }
    }

    Cell path[ROW * COL]; // Storage for path
    int pathIndex = 0;

    // Start the Depth First Search
    if (!dfs(grid, src, dest, visited, path, &pathIndex)) {
        printf("Path doesn't exist!\n");
    }

    return 0;
}