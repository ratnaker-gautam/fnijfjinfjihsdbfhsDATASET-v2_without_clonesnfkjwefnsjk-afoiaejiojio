//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5

// Function to display the maze with the solution path
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf(" 1 "); // Path
            } else if (maze[i][j] == -1) {
                printf(" . "); // Solution path
            } else {
                printf(" 0 "); // Wall or space
            }
        }
        printf("\n");
    }
}

// Function to check if it's safe to move to the cell (x, y)
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function to solve the maze using DFS
bool solveMazeUtil(int maze[N][N], int x, int y) {
    // If (x, y) is the bottom-right corner, return true
    if (x == N - 1 && y == N - 1) {
        maze[x][y] = -1; // Mark the path
        return true;
    }

    // Check if it is safe to move to (x, y)
    if (isSafe(maze, x, y)) {
        // Mark the cell as part of the solution path
        maze[x][y] = -1;

        // Move in all possible directions (down, right, up, left)
        if (solveMazeUtil(maze, x + 1, y)) return true; // Down
        if (solveMazeUtil(maze, x, y + 1)) return true; // Right
        if (solveMazeUtil(maze, x - 1, y)) return true; // Up
        if (solveMazeUtil(maze, x, y - 1)) return true; // Left

        // If none of the moves work, backtrack
        maze[x][y] = 1; // Unmark the cell
    }
    
    return false; // No solution found
}

// Function to solve the maze
void solveMaze(int maze[N][N]) {
    if (!solveMazeUtil(maze, 0, 0)) {
        printf("No solution exists\n");
        return;
    }
    printMaze(maze);
}

int main() {
    // Define a maze where 1 is a valid path and 0 is a wall
    int maze[N][N] = {
        {1, 0, 0, 0, 0},
        {1, 1, 0, 1, 0},
        {0, 1, 0, 1, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 1, 1}
    };

    printf("Original Maze:\n");
    printMaze(maze);

    printf("\nPath to exit:\n");
    solveMaze(maze);

    return 0;
}