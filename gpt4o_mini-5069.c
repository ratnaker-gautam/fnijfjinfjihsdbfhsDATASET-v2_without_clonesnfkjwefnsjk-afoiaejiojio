//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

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

// Function to check if the current position is valid in the maze
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Recursive function to find the path
int solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // If we have reached the bottom-right corner, mark it and return true
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return 1;
    }

    // Check if the current position is valid
    if (isSafe(maze, x, y)) {
        // Mark the current cell as part of the solution path
        sol[x][y] = 1;

        // Move forward in the x direction
        if (solveMazeUtil(maze, x + 1, y, sol))
            return 1;

        // If moving in x direction doesn't lead to a solution, then try moving down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol))
            return 1;

        // If none of the above movements work, unmark this cell (backtracking)
        sol[x][y] = 0;
        return 0;
    }
    return 0;
}

// Function to find the path in the maze
void solveMaze(int maze[N][N]) {
    int sol[N][N] = {0}; // Solution matrix

    if (solveMazeUtil(maze, 0, 0, sol) == 0) {
        printf("No solution exists\n");
        return;
    }

    printMaze(sol);
}

int main() {
    // Define a maze where 0 is the path and 1 is the wall
    int maze[N][N] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 0, 1, 1, 0}
    };

    printf("Given maze:\n");
    printMaze(maze);
    
    printf("\nThe solution is:\n");
    solveMaze(maze);
    
    return 0;
}