//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5 // Size of the maze

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the cell is valid
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function to find the path
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // If (x, y) is the bottom right corner, maze is solved
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return true;
    }

    // Check if current position is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        sol[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, sol)) {
            return true;
        }

        // If moving in x direction doesn't lead to a solution, then
        // move down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol)) {
            return true;
        }

        // If none of the above movements work, BACKTRACK
        sol[x][y] = 0;
        return false;
    }
    return false;
}

// Wrapper function to solve the maze
bool solveMaze(int maze[N][N]) {
    int sol[N][N] = {0}; // Solution Matrix

    if (solveMazeUtil(maze, 0, 0, sol) == false) {
        printf("No solution exists\n");
        return false;
    }

    printMaze(sol); // Print the solution
    return true;
}

// Main function to execute the program
int main() {
    int maze[N][N] = {
        {1, 0, 0, 0, 0},
        {1, 1, 0, 1, 0},
        {0, 1, 0, 1, 0},
        {0, 1, 1, 1, 1},
        {0, 0, 0, 0, 1}
    };

    printf("Maze:\n");
    printMaze(maze);

    printf("\nSolution path (1 for path, 0 for no path):\n");
    solveMaze(maze);

    return 0;
}