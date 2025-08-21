//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define ROW 5
#define COL 5

// Creating a structure to represent a cell in the grid
typedef struct {
    int x;
    int y;
} Cell;

// Function prototypes
void printGrid(int grid[ROW][COL]);
int isSafe(int grid[ROW][COL], int row, int col);
int pathFinding(int grid[ROW][COL], int visited[ROW][COL], int x, int y, Cell path[], int pathIndex);
void findPaths(int grid[ROW][COL]);

int main() {
    int grid[ROW][COL] = {
        {1, 0, 0, 0, 0},
        {1, 1, 0, 1, 1},
        {0, 1, 0, 0, 1},
        {0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1}
    };
    
    printf("Initial grid:\n");
    printGrid(grid);
    
    printf("\nFinding paths from top-left to bottom-right...\n");
    findPaths(grid);

    return 0;
}

// Function to print the grid
void printGrid(int grid[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell can be included in the path
int isSafe(int grid[ROW][COL], int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && grid[row][col] == 1);
}

// Recursive function to find paths using Backtracking
int pathFinding(int grid[ROW][COL], int visited[ROW][COL], int x, int y, Cell path[], int pathIndex) {
    // Base case: If reached the bottom-right corner
    if (x == ROW - 1 && y == COL - 1) {
        path[pathIndex].x = x;
        path[pathIndex].y = y;
        for (int i = 0; i <= pathIndex; i++) {
            printf("Path [%d]: (%d, %d)\n", i, path[i].x, path[i].y);
        }
        return 1; // Path found
    }

    // Move to the current cell and mark it visited
    visited[x][y] = 1;
    path[pathIndex].x = x;
    path[pathIndex].y = y;
    pathIndex++;

    // Explore all possible movements (down, right, up, left)
    int rowMove[] = {1, 0, -1, 0}; // Down, Right, Up, Left
    int colMove[] = {0, 1, 0, -1};

    // Explore each direction
    for (int i = 0; i < 4; i++) {
        int newX = x + rowMove[i];
        int newY = y + colMove[i];

        if (isSafe(grid, newX, newY) && !visited[newX][newY]) {
            if (pathFinding(grid, visited, newX, newY, path, pathIndex)) {
                return 1; // Path found in recursion
            }
        }
    }

    // Backtrack: Unmark this cell as visited
    visited[x][y] = 0;
    return 0; // No path found for this route
}

// Function to initiate pathfinding
void findPaths(int grid[ROW][COL]) {
    int visited[ROW][COL] = {0};
    Cell path[ROW * COL];
    
    if (!pathFinding(grid, visited, 0, 0, path, 0)) {
        printf("No paths available from start to finish!\n");
    } else {
        printf("Paths found!\n");
    }
}