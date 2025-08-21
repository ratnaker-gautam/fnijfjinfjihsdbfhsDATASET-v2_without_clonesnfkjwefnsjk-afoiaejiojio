//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Dimension of the maze
#define TRUE 1
#define FALSE 0

// Directions - right, down, left, up
int rowDir[] = {0, 1, 0, -1};
int colDir[] = {1, 0, -1, 0};

// Maze definition
int maze[N][N] = {
    {1, 0, 0, 0, 0},
    {1, 1, 0, 1, 1},
    {0, 1, 0, 0, 0},
    {0, 1, 1, 1, 1},
    {0, 0, 0, 0, 1},
};

// Function to check if a cell is valid
int isValid(int x, int y, int visited[N][N]) {
    // Retrun true if cell is within bounds and not a wall and not visited
    return (x >= 0 && y >= 0 && x < N && y < N && maze[x][y] == 1 && !visited[x][y]);
}

// Recursive function for DFS pathfinding
int findPath(int x, int y, int visited[N][N], int path[N][N]) {
    // If we reached the bottom-right corner, return true
    if (x == N - 1 && y == N - 1) {
        path[x][y] = 1; // mark the exit
        return TRUE;
    }

    // Mark the cell as visited
    visited[x][y] = TRUE;
    path[x][y] = 1; // mark path

    // Explore all possible directions
    for (int direction = 0; direction < 4; direction++) {
        int newX = x + rowDir[direction];
        int newY = y + colDir[direction];

        if (isValid(newX, newY, visited)) {
            // Recursively call findPath
            if (findPath(newX, newY, visited, path)) {
                return TRUE;
            }
        }
    }

    // If none of the directions worked out, backtrack and unmark the cell
    path[x][y] = 0;
    return FALSE;
}

// Function to initialize the pathfinding
void solveMaze() {
    int visited[N][N] = {0}; // Visited array
    int path[N][N] = {0}; // Path array

    // Start from the top-left corner
    if (findPath(0, 0, visited, path)) {
        printf("Path to the exit:\n");
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (path[i][j] == 1) {
                    printf("(%d, %d) ", i, j);
                }
            }
        }
        printf("\n");
    } else {
        printf("No path found from top-left to bottom-right.\n");
    }
}

int main() {
    // Call the maze solver
    solveMaze();
    return 0;
}