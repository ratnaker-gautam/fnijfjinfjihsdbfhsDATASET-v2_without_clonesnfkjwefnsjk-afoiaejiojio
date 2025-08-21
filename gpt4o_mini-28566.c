//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

#define N 5  // Size of the maze (N x N)
#define TRUE 1
#define FALSE 0

// Function prototypes
void printMaze(int maze[N][N]);
int solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]);
int isSafe(int maze[N][N], int x, int y);

int main() {
    int maze[N][N] = {
        {0, 0, 0, 1, 0},
        {1, 0, 1, 0, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0}
    };
    
    int solution[N][N] = {0}; // To store the solution path
    
    printf("Maze:\n");
    printMaze(maze);
    
    if (solveMazeUtil(maze, 0, 0, solution) == FALSE) {
        printf("No solution found.\n");
    } else {
        printf("Solution Path:\n");
        printMaze(solution);
    }
    
    return 0;
}

// Recursive function to solve the maze
int solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    // Base case: If (x, y) is the bottom-right corner, the maze is solved
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1; // Mark as part of solution
        return TRUE;
    }

    // Check if current position is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        solution[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, solution) == TRUE) {
            return TRUE;
        }

        // If moving in x direction didn't work, try moving down in y direction
        if (solveMazeUtil(maze, x, y + 1, solution) == TRUE) {
            return TRUE;
        }

        // If neither movement worked, backtrack: unmark x, y
        solution[x][y] = 0;
    }
    
    return FALSE; // This position doesn't lead to a solution
}

// Utility function to check if x, y is a valid index
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 0)
                printf(" . "); // Open path
            else if (maze[i][j] == 1)
                printf(" # "); // Wall
            else
                printf(" * "); // Part of solution path
        }
        printf("\n");
    }
}