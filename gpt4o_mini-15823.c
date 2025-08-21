//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Size of the maze

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf("  "); // Path
            } else if (maze[i][j] == 0) {
                printf("██"); // Wall
            } else {
                printf("XX"); // Visited cell
            }
        }
        printf("\n");
    }
}

// Function to check if a cell is valid and open
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function for maze solving
int solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    // Check if we have reached the goal
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return 1; // Path found
    }

    // Check if the current cell is valid
    if (isSafe(maze, x, y)) {
        solution[x][y] = 1; // Mark the cell as part of the solution

        // Move in the x direction
        if (solveMazeUtil(maze, x + 1, y, solution)) {
            return 1;
        }

        // Move down in the y direction
        if (solveMazeUtil(maze, x, y + 1, solution)) {
            return 1;
        }

        // Move in the x direction back (left)
        if (solveMazeUtil(maze, x - 1, y, solution)) {
            return 1;
        }

        // Move back in the y direction (up)
        if (solveMazeUtil(maze, x, y - 1, solution)) {
            return 1;
        }

        // Unmark the cell (backtrack)
        solution[x][y] = 0;
        return 0; // No path found
    }
    return 0; // Cell is not valid
}

// Main function to solve the maze
void solveMaze(int maze[N][N]) {
    int solution[N][N] = {0}; // Solution matrix

    if (solveMazeUtil(maze, 0, 0, solution) == 0) {
        printf("No solution exists\n");
        return;
    }
    printMaze(solution);
}

int main() {
    // Construct a maze
    int maze[N][N] = {
        {1, 0, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 1, 1, 0, 1},
        {0, 0, 1, 0, 1},
        {1, 1, 1, 1, 1}
    };

    printf("Original Maze:\n");
    printMaze(maze);

    printf("\nSolution Path:\n");
    solveMaze(maze);

    return 0;
}