//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Size of the maze

// The maze is defined by a 2D array
int maze[N][N] = {
    {1, 0, 0, 0, 0},
    {1, 1, 1, 1, 0},
    {0, 0, 0, 1, 0},
    {0, 1, 1, 1, 1},
    {0, 0, 0, 0, 1}
};

// Function prototypes
int solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]);
void printSolution(int sol[N][N]);
int isSafe(int maze[N][N], int x, int y);

int main() {
    int sol[N][N] = { { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 } };

    if (solveMazeUtil(maze, 0, 0, sol) == 0) {
        printf("Solution doesn't exist\n");
    } else {
        printSolution(sol);
    }

    return 0;
}

// This function solves the Maze using backtracking
int solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // Check if x, y is a goal position
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return 1;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        sol[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, sol) == 1) {
            return 1;
        }

        // If moving in x direction doesn't give a solution
        // then move down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol) == 1) {
            return 1;
        }

        // If none of the above movements work, then BACKTRACK
        sol[x][y] = 0;
        return 0;
    }

    return 0;
}

// A utility function to check if x, y is valid
// index for N*N maze
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// A utility function to print the solution
void printSolution(int sol[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", sol[i][j]);
        }
        printf("\n");
    }
}