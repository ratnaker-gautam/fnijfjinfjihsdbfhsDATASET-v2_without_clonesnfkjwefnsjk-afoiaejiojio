//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: creative
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define N 10  // Define the size of the maze

// Define the maze
int maze[N][N] = {
    {1, 0, 1, 1, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 0, 0, 1, 0, 0, 1},
    {1, 1, 1, 1, 0, 1, 1, 1, 0, 1},
    {0, 0, 0, 1, 0, 0, 0, 1, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 0, 1, 1},
    {1, 0, 1, 0, 0, 0, 1, 0, 0, 1}
};

// Function to print the maze
void printMaze(int maze[N][N], bool solution[N][N]) {
    printf("Maze:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (solution[i][j]) {
                printf(" * ");
            } else if (maze[i][j]) {
                printf(" . ");
            } else {
                printf(" # ");
            }
        }
        printf("\n");
    }
}

// Function to check whether the current position is valid
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function to solve the maze
bool solveMazeUtil(int maze[N][N], int x, int y, bool solution[N][N]) {
    // If (x, y) is the goal (bottom-right corner)
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = true;
        return true;
    }

    // Check if the current position is valid
    if (isSafe(maze, x, y)) {
        // Mark the current cell as part of the solution
        solution[x][y] = true;

        // Move forward in the x direction (down)
        if (solveMazeUtil(maze, x + 1, y, solution)) {
            return true;
        }

        // If moving down doesn't lead to a solution,
        // then move in the y direction (right)
        if (solveMazeUtil(maze, x, y + 1, solution)) {
            return true;
        }

        // If neither moving down nor moving right leads to a solution,
        // backtrack: unmark this cell
        solution[x][y] = false;
    }

    return false;
}

// Function to solve the maze
bool solveMaze(int maze[N][N]) {
    bool solution[N][N] = { false }; // Create a solution maze

    if (solveMazeUtil(maze, 0, 0, solution) == false) {
        printf("No solution exists\n");
        return false;
    }

    printMaze(maze, solution);
    return true;
}

// Main function
int main() {
    printf("Welcome to the Maze Route Finder!\n");
    if (solveMaze(maze)) {
        printf("A path has been found through the maze!\n");
    } else {
        printf("Unfortunately, no path can be found through this maze.\n");
    }
    return 0;
}