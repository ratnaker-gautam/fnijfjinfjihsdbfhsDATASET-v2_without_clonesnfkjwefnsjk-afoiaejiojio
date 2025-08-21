//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5 // Size of the maze

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf(" # ");
            } else if (maze[i][j] == 0) {
                printf(" . ");
            } else {
                printf(" X ");
            }
        }
        printf("\n");
    }
}

// Function to check if the current position is safe to move
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Recursive function to solve the maze
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // If (x, y) is the bottom-right corner of the maze
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return true;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        sol[x][y] = 1; // Mark x, y as part of solution path

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, sol)) {
            return true;
        }

        // If moving in x direction doesn't lead to a solution
        // then move down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol)) {
            return true;
        }

        // If none of the above movements work, 
        // then backtrack: unmark x, y as part of solution path
        sol[x][y] = 0;
    }
    return false;
}

// Function to solve the maze
bool solveMaze(int maze[N][N]) {
    int sol[N][N] = { { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 } };

    if (solveMazeUtil(maze, 0, 0, sol) == false) {
        printf("No solution exists\n");
        return false;
    }

    printMaze(sol);
    return true;
}

// Main function
int main() {
    int maze[N][N] = { { 0, 1, 0, 0, 0 },
                       { 0, 1, 0, 1, 0 },
                       { 0, 0, 0, 1, 0 },
                       { 0, 1, 0, 0, 0 },
                       { 0, 0, 0, 1, 0 } };

    printf("Given maze:\n");
    printMaze(maze);

    if (solveMaze(maze)) {
        printf("\nA solution exists!\n");
    } else {
        printf("\nNo solution found.\n");
    }

    return 0;
}