//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define N 10 // Size of the maze (10x10)

// Function prototypes
void printMaze(int maze[N][N]);
int isSafe(int maze[N][N], int x, int y);
int solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]);
void printSolution(int sol[N][N]);

// Helper function to print the maze
void printMaze(int maze[N][N]) {
    printf("Current Maze:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf("  # "); // Blocked path
            } else {
                printf("  . "); // Free path
            }
        }
        printf("\n");
    }
}

// Function to check if x, y is a valid move
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Function to solve the maze using DFS
int solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // If (x, y) is the bottom-right corner of the maze
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1; // Mark cell as part of solution
        printSolution(sol);
        return 1; // Found a path
    }

    // Check if the cell is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        sol[x][y] = 1;

        // Move forward in the x direction
        if (solveMazeUtil(maze, x + 1, y, sol)) {
            return 1; // Path found
        }

        // If moving in x direction doesn't lead to a solution,
        // then move down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol)) {
            return 1; // Path found
        }

        // If moving down doesn't lead to a solution,
        // then move left
        if (solveMazeUtil(maze, x - 1, y, sol)) {
            return 1; // Path found
        }

        // If moving left doesn't lead to a solution,
        // then move up
        if (solveMazeUtil(maze, x, y - 1, sol)) {
            return 1; // Path found
        }

        // If none of the options worked out, backtrack
        sol[x][y] = 0; // Unmark cell
        return 0; // No path found
    }

    return 0; // Cell is not valid
}

// Print the solution path
void printSolution(int sol[N][N]) {
    printf("Found a Path:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (sol[i][j] == 1) {
                printf("  * "); // Part of the solution
            } else {
                printf("  . "); // Not part of the solution
            }
        }
        printf("\n");
    }
}

int main() {
    // Define the maze (0 - path, 1 - wall)
    int maze[N][N] = {
        {0, 1, 0, 0, 0, 1, 0, 1, 0, 0},
        {0, 1, 0, 1, 0, 0, 0, 1, 1, 0},
        {0, 0, 0, 1, 1, 1, 0, 1, 0, 0},
        {1, 1, 0, 0, 0, 1, 0, 1, 1, 0},
        {0, 0, 0, 1, 0, 1, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 1, 1, 1, 1, 1},
        {0, 1, 1, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 1, 1, 1, 1, 1},
        {1, 1, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 1, 1, 1, 0, 0, 0, 1, 0}
    };

    // Print the initial maze
    printMaze(maze);

    // Solution matrix
    int sol[N][N] = {0}; // Initially no path found

    // Start finding the path from (0, 0)
    if (solveMazeUtil(maze, 0, 0, sol) == 0) {
        printf("No solution exists\n");
    }

    return 0;
}