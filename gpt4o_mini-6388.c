//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: modular
#include <stdio.h>
#include <stdbool.h>

#define N 5  // Define the size of the maze

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == -1)
                printf(" * ");  // mark the path
            else
                printf(" %d ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if cell (x, y) is valid
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

// Recursive function to solve the maze using backtracking
bool solveMazeUtil(int maze[N][N], int x, int y) {
    // If (x, y) is the bottom-right corner, we have found a solution
    if (x == N - 1 && y == N - 1) {
        maze[x][y] = -1;  // mark as part of the solution path
        return true;
    }

    // Check if the current position is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        maze[x][y] = -1;  // mark as part of the path

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y))
            return true;

        // If moving in x direction doesn't give a solution
        // then move down in y direction
        if (solveMazeUtil(maze, x, y + 1))
            return true;

        // If none of the movements work, unmark x, y as part of solution path
        maze[x][y] = 0;
        return false;
    }

    return false;
}

// Function to solve the maze
void solveMaze(int maze[N][N]) {
    if (!solveMazeUtil(maze, 0, 0))
        printf("No solution found\n");
    else
        printMaze(maze);  // Print the maze with the solution path
}

// Main function
int main() {
    // Define a maze as a 2D array
    int maze[N][N] = {
        {0, 0, 1, 0, 0},
        {1, 0, 1, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 1, 1, 1, 0}
    };

    printf("Initial Maze:\n");
    printMaze(maze);

    printf("\nFinding path through the maze...\n\n");
    solveMaze(maze);

    return 0;
}