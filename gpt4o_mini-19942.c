//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Size of the Maze

// Function to print the maze
void printMaze(int maze[N][N]) {
    printf("Maze Representation:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf("  ▓  "); // Path
            else if (maze[i][j] == 0)
                printf("  ░  "); // Wall
            else
                printf("  *  "); // Part of solution path
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if the current position is within the bounds of the maze
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function to solve the Maze using DFS
int solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    // If we have reached the bottom right corner, we end the recursion
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 3; // Mark the solution path
        return 1;
    }
    
    // Check if maze[x][y] is part of the path
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of the solution path
        solution[x][y] = 3;
        
        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, solution))
            return 1;

        // If moving in x direction didn't work, move down in y direction
        if (solveMazeUtil(maze, x, y + 1, solution))
            return 1;

        // Backtrack: unmark x, y as part of the solution path
        solution[x][y] = 0;
    }
    return 0;
}

// Function to solve the Maze
int solveMaze(int maze[N][N]) {
    // Creating a solution matrix to keep track of the solution path
    int solution[N][N] = { {0, 0, 0, 0, 0},
                          {0, 0, 0, 0, 0},
                          {0, 0, 0, 0, 0},
                          {0, 0, 0, 0, 0},
                          {0, 0, 0, 0, 0} };

    if (solveMazeUtil(maze, 0, 0, solution) == 0) {
        printf("No solution exists!\n");
        return 0;
    }

    // Print the solution path
    printf("Solution Path:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", solution[i][j]);
        }
        printf("\n");
    }
    return 1;
}

// Main Function
int main() {
    // Let's define the maze! 1 is a path and 0 is a wall
    int maze[N][N] = { {1, 0, 1, 0, 1},
                       {1, 1, 1, 0, 1},
                       {0, 0, 0, 1, 0},
                       {1, 1, 0, 1, 1},
                       {1, 0, 0, 0, 1} };

    // Print maze before we solve it
    printMaze(maze);
    
    // Let's solve the maze! Ready, set, go!
    solveMaze(maze);

    // Print the original maze representation after solving
    printMaze(maze);

    return 0;
}