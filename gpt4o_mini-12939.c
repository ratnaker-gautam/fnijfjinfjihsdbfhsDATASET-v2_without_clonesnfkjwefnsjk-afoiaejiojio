//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define N 4  // Size of the maze NxN

// Function to check if a move is valid
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Function to solve the Maze using Backtracking
int solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    // If (x,y) is the bottom-right corner
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return 1;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x,y as part of solution path
        solution[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, solution)) 
            return 1;

        // If moving in x direction does not lead to a solution
        // then move down in y direction
        if (solveMazeUtil(maze, x, y + 1, solution)) 
            return 1;

        // If none of the above movements work then BACKTRACK:
        solution[x][y] = 0;
        return 0;
    }
    return 0;
}

// Function to solve the Maze
void solveMaze(int maze[N][N]) {
    int solution[N][N] = { {0, 0, 0, 0},
                           {0, 0, 0, 0},
                           {0, 0, 0, 0},
                           {0, 0, 0, 0} };

    if (solveMazeUtil(maze, 0, 0, solution) == 0) {
        printf("Solution doesn't exist\n");
        return;
    }

    printSolution(solution);
}

// Utility function to print the solution
void printSolution(int solution[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", solution[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    int maze[N][N] = { { 1, 0, 0, 0 },
                       { 1, 1, 0, 1 },
                       0, 1, 0, 0,
                       1, 1, 1, 1 } ;

    solveMaze(maze);
    return 0;
}