//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Size of the maze (5x5)

// Function prototypes
void printSolution(int sol[N][N]);
int isSafe(int maze[N][N], int x, int y);
int solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]);
int solveMaze(int maze[N][N]);

// A utility function to print the solution matrix
void printSolution(int sol[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", sol[i][j]);
        }
        printf("\n");
    }
}

// A utility function to check if x, y is valid index for N*N maze
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Using backtracking to solve the maze
int solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // If x,y is the bottom-right corner, we've found a solution
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return 1;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y) == 1) {
        // Mark x,y as part of solution path
        sol[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, sol) == 1)
            return 1;

        // If moving in x direction doesn't give solution then
        // Move down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol) == 1)
            return 1;

        // If none of the above movements work, then BACKTRACK
        sol[x][y] = 0;
        return 0;
    }
    return 0;
}

// Solves the maze using solveMazeUtil function
int solveMaze(int maze[N][N]) {
    int sol[N][N]; // This will hold the solution path
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            sol[i][j] = 0; // Initialize solution matrix to 0
        }
    }

    if (solveMazeUtil(maze, 0, 0, sol) == 0) {
        printf("No solution exists\n");
        return 0;
    }

    printSolution(sol);
    return 1;
}

// Main function
int main() {
    // Example Maze (1 = path, 0 = blocked)
    int maze[N][N] = {
        { 1, 0, 0, 0, 0 },
        { 1, 1, 0, 1, 0 },
        { 0, 1, 0, 0, 0 },
        { 0, 1, 1, 1, 0 },
        { 0, 0, 0, 1, 1 }
    };

    printf("The given maze is:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", maze[i][j]);
        }
        printf("\n");
    }

    // Starting the maze solver
    solveMaze(maze);
    
    return 0;
}