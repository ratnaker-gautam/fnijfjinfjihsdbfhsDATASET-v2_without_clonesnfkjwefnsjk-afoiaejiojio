//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define N 5

// Function prototypes
void printMaze(int maze[N][N]);
int isSafe(int maze[N][N], int x, int y);
int solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]);
void displaySolution(int sol[N][N]);

// Print the maze 
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

// Check if x, y is a valid move
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Solve the maze using backtracking
int solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // If (x, y) is the bottom-right corner of the maze
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return 1; // Found a solution
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        sol[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, sol))
            return 1;

        // If moving in x direction doesn't work
        // then move down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol))
            return 1;

        // If none of the above movements work then 
        // BACKTRACK: unmark x, y as part of solution path
        sol[x][y] = 0;
        return 0;
    }

    return 0; // This path is not a valid part of the solution
}

// Wrapper function to solve the maze
int solveMaze(int maze[N][N]) {
    int sol[N][N] = { { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 } };

    if (solveMazeUtil(maze, 0, 0, sol) == 0) {
        printf("No solution exists\n");
        return 0;
    }

    displaySolution(sol);
    return 1;
}

// Display the solution
void displaySolution(int sol[N][N]) {
    printf("Solution path in the maze is:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", sol[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    int maze[N][N] = { { 1, 0, 0, 0, 0 },
                       { 1, 1, 0, 1, 0 },
                       { 0, 1, 0, 0, 0 },
                       { 0, 1, 1, 1, 1 },
                       { 0, 0, 0, 0, 1 } };

    printf("Given maze is:\n");
    printMaze(maze);
    
    solveMaze(maze);
    
    return 0;
}