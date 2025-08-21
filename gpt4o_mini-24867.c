//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Size of the maze

// Function to print the maze path
void printPath(int path[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (path[i][j] == 1) {
                printf(" * "); // Indicates path
            } else {
                printf(" . "); // Empty space
            }
        }
        printf("\n");
    }
}

// Function to check if x, y is a valid move
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Recursive function to find the path
int findPath(int maze[N][N], int x, int y, int path[N][N]) {
    // If (x,y) is the bottom-right corner, return true
    if (x == N - 1 && y == N - 1) {
        path[x][y] = 1; // Mark the path
        return 1;
    }

    // Check if current position is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of the solution path
        path[x][y] = 1;

        // Move forward in x direction
        if (findPath(maze, x + 1, y, path))
            return 1;

        // If moving in x direction doesn't give a solution
        // then move down in y direction
        if (findPath(maze, x, y + 1, path))
            return 1;

        // If none of the above movements work
        // Then unmark x, y as part of the solution path
        path[x][y] = 0;
        return 0;
    }
    
    return 0; // Backtracking
}

// Function to solve the maze using backtracking
void solveMaze(int maze[N][N]) {
    int path[N][N] = {0}; // Create a 2D arrays to store the path
    if (findPath(maze, 0, 0, path) == 0) {
        printf("No path found!\n");
    } else {
        printf("Path to exit:\n");
        printPath(path);
    }
}

int main() {
    // Define a maze
    int maze[N][N] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {1, 1, 0, 0, 0},
        {0, 0, 1, 1, 0}
    };
    
    // Solve the maze
    solveMaze(maze);
    return 0;
}