//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10

// Function prototypes
void printMaze(int maze[N][N]);
bool isSafe(int maze[N][N], int x, int y);
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]);
bool solveMaze(int maze[N][N]);

int main() {
    int maze[N][N] = { 
        { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 1, 0, 1, 1, 0, 0, 1, 0, 0 },
        { 0, 1, 0, 0, 1, 0, 1, 0, 0, 0 },
        { 0, 1, 1, 1, 1, 0, 1, 1, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0, 1, 1, 1, 0, 1, 1, 1, 0, 0 },
        { 0, 0, 0, 1, 0, 0, 0, 0, 0, 1 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 1, 0, 0, 0, 1 },
        { 0, 1, 1, 1, 0, 1, 1, 1, 1, 1 } 
    };

    printf("Maze:\n");
    printMaze(maze);

    if (solveMaze(maze))
        printf("\nSolution found!\n");
    else
        printf("\nNo solution exists.\n");

    return 0;
}

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

// Check if x, y is valid index for N*N maze
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function to solve the maze
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // Base case: If (x,y) is the bottom right corner
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return true;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of the solution path
        sol[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, sol))
            return true;

        // If moving in x direction doesn't give solution then
        // Move down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol))
            return true;

        // If none of the above movements works then BACKTRACK
        sol[x][y] = 0;
        return false;
    }

    return false;
}

// Function to solve the maze
bool solveMaze(int maze[N][N]) {
    int sol[N][N] = { { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } };

    if (!solveMazeUtil(maze, 0, 0, sol)) {
        return false;
    }

    // Print the solution
    printf("One possible solution path is:\n");
    printMaze(sol);
    return true;
}