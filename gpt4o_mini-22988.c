//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10 // Size of the maze (N x N)

// Function Prototypes
void printMaze(int maze[N][N]);
bool isSafe(int maze[N][N], int x, int y);
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]);
bool solveMaze(int maze[N][N]);

int main() {
    // Configurable maze layout (0 = path, 1 = wall)
    int maze[N][N] = {
        {0, 1, 0, 0, 0, 0, 1, 0, 1, 0},
        {0, 1, 0, 1, 1, 0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0, 0, 0, 1, 1, 0},
        {1, 1, 0, 1, 1, 1, 1, 0, 1, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0}
    };

    printf("Maze:\n");
    printMaze(maze);

    if (solveMaze(maze) == false) {
        printf("Solution doesn't exist\n");
    }
    return 0;
}

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf("█ "); // Wall
            } else {
                printf("  "); // Path
            }
        }
        printf("\n");
    }
}

// Function to check if (x, y) is valid index for N*N maze
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Function to solve the maze using Backtracking
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // If (x, y) is the bottom-right corner, we have reached the destination
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return true;
    }

    // Check if it's safe to move to the cell (x, y)
    if (isSafe(maze, x, y)) {
        sol[x][y] = 1; // Mark the cell as part of the solution

        // Move forward in the x direction (down)
        if (solveMazeUtil(maze, x + 1, y, sol)) {
            return true;
        }

        // If moving down doesn't lead to a solution, move to the right
        if (solveMazeUtil(maze, x, y + 1, sol)) {
            return true;
        }

        // If neither direction works out, backtrack
        sol[x][y] = 0; // Unmark the cell (backtrack)
    }
    return false;
}

// Solves the maze problem using solveMazeUtil
bool solveMaze(int maze[N][N]) {
    int sol[N][N] = { {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0} };

    if (solveMazeUtil(maze, 0, 0, sol) == false) {
        return false; // No solution
    }

    printf("Solution Path:\n");
    printMaze(sol); // Print the solution path
    return true;
}