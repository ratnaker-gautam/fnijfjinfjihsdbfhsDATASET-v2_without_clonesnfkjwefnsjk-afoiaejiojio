//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5  // Size of the maze

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf(" . "); // Available path
            else
                printf(" # "); // Wall
        }
        printf("\n");
    }
}

// Function to check if a given cell (x, y) is valid and can be part of the path
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function to solve the maze using DFS
bool solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    // If (x, y) is the goal, return true
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return true;
    }

    // Check if the current position is valid
    if (isSafe(maze, x, y)) {
        // Mark the cell as part of the solution path
        solution[x][y] = 1;

        // Move forward in the x direction
        if (solveMazeUtil(maze, x + 1, y, solution))
            return true;

        // If moving in x direction doesn't lead to a solution, move down in y direction
        if (solveMazeUtil(maze, x, y + 1, solution))
            return true;

        // If neither direction is viable, backtrack
        solution[x][y] = 0;
        return false;
    }
    return false;
}

// Wrapper function to solve the maze
bool solveMaze(int maze[N][N]) {
    int solution[N][N] = { { 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0 } };

    if (solveMazeUtil(maze, 0, 0, solution) == false) {
        printf("Solution doesn't exist\n");
        return false;
    }

    printMaze(solution);
    return true;
}

int main() {
    // Example maze (0's are walls, 1's are paths)
    int maze[N][N] = { { 1, 0, 1, 1, 1 },
                       { 1, 0, 0, 0, 1 },
                       { 0, 0, 1, 0, 1 },
                       { 1, 0, 1, 0, 1 },
                       { 1, 1, 1, 0, 1 } };

    printf("Maze:\n");
    printMaze(maze);

    printf("\nFinding path...\n");
    if (solveMaze(maze)) {
        printf("Path found!\n");
    } else {
        printf("No path exists.\n");
    }

    return 0;
}