//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: satisfied
#include <stdio.h>
#include <stdbool.h>

#define N 5 // Define the size of the maze

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf(" * "); // Path
            else
                printf("   "); // Wall
        }
        printf("\n");
    }
}

// Check if the cell is valid for movement
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Solve the maze using backtracking
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // If (x, y) is the bottom right cell of the maze, return true
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return true;
    }
    
    // Check if the current cell is safe
    if (isSafe(maze, x, y)) {
        // Mark the cell as part of the solution path
        sol[x][y] = 1;

        // Move right
        if (solveMazeUtil(maze, x, y + 1, sol))
            return true;

        // Move down
        if (solveMazeUtil(maze, x + 1, y, sol))
            return true;

        // If none of the above movements worked, unmark the cell
        sol[x][y] = 0;
        return false;
    }
    
    return false; // backtracking
}

// Function to solve the maze
void solveMaze(int maze[N][N]) {
    int sol[N][N] = { { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 },
                      { 0, 0, 0, 0, 0 } };

    if (solveMazeUtil(maze, 0, 0, sol) == false) {
        printf("No solution found\n");
        return;
    }
    
    printMaze(sol);
}

int main() {
    int maze[N][N] = { { 1, 0, 1, 1, 1 },
                       { 1, 0, 0, 0, 1 },
                       { 1, 1, 1, 0, 1 },
                       { 0, 0, 1, 1, 1 },
                       { 0, 0, 0, 0, 1 } };

    printf("Original Maze:\n");
    printMaze(maze);
    printf("\nPath through the Maze:\n");
    solveMaze(maze);

    return 0;
}