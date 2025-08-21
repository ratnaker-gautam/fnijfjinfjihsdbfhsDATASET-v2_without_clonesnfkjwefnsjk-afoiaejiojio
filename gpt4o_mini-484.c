//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: standalone
#include <stdio.h>
#include <stdbool.h>

#define N 5 // Define the size of the maze (N x N)

// Function prototypes
void printMaze(int maze[N][N]);
bool isSafe(int maze[N][N], int x, int y);
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]);
void solveMaze(int maze[N][N]);

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if x, y is a valid cell
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// A utility function to solve Maze problem using backtracking
bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    // Base case: if x, y is the bottom-right corner
    if (x == N-1 && y == N-1) {
        sol[x][y] = 1;
        return true;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        sol[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, sol)) 
            return true;

        // If moving in x direction doesn't give solution then 
        // Move down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol)) 
            return true;

        // If none of the above movements work then BACKTRACK
        sol[x][y] = 0; 
        return false;
    }
    return false;
}

// Function to solve the Maze problem
void solveMaze(int maze[N][N]) {
    int sol[N][N] = { {0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0} };

    if (solveMazeUtil(maze, 0, 0, sol) == false) {
        printf("Solution doesn't exist\n");
        return;
    }

    printMaze(sol);
}

// Main function
int main() {
    int maze[N][N] = { {1, 0, 0, 0, 0},
                       {1, 1, 0, 1, 0},
                       {0, 1, 0, 0, 0},
                       {0, 1, 1, 1, 1},
                       {0, 0, 0, 0, 1} };
    
    printf("Given maze:\n");
    printMaze(maze);
    printf("\nPath from top-left to bottom-right:\n");
    solveMaze(maze);
    
    return 0;
}