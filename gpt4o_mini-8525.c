//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5  // Dimension of the maze

// Function to solve the maze using DFS
bool solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]);

// Utility function to check if x, y is valid index for N*N maze
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Function to print the solution path
void printSolution(int solution[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf(" %d ", solution[i][j]);
        printf("\n");
    }
}

// Main function to solve the maze problem
bool solveMaze(int maze[N][N]) {
    int solution[N][N];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            solution[i][j] = 0;

    if (solveMazeUtil(maze, 0, 0, solution) == false) {
        printf("No solution exists\n");
        return false;
    }

    printSolution(solution);
    return true;
}

// Recursive function to solve the maze
bool solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    // If (x, y) is the bottom-right corner of the maze
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return true;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y) == true) {
        // Mark x, y as part of solution path
        solution[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, solution) == true)
            return true;

        // If moving in x doesn't lead to a solution then move down in y direction
        if (solveMazeUtil(maze, x, y + 1, solution) == true)
            return true;

        // If none of the above movements worked then BACKTRACK:
        solution[x][y] = 0;
        return false;
    }

    return false;
}

int main() {
    // Maze representation, 1 means path and 0 means blocked path
    int maze[N][N] = {
        { 1, 0, 0, 0, 0 },
        { 1, 1, 0, 1, 0 },
        { 0, 1, 0, 0, 0 },
        { 0, 0, 1, 1, 1 },
        { 0, 0, 0, 0, 1 }
    };

    solveMaze(maze);
    return 0;
}