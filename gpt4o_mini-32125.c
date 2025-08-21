//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Define the size of the maze

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf("  "); // Print space for path
            } else {
                printf("%% "); // Print wall
            }
        }
        printf("\n");
    }
}

// Function to check if x, y is a valid position in the maze
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function to find the path in the maze
int findPath(int maze[N][N], int x, int y, int solution[N][N]) {
    // If (x, y) is the destination (bottom-right corner)
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return 1;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of the solution path
        solution[x][y] = 1;

        // Move forward in x direction
        if (findPath(maze, x + 1, y, solution)) {
            return 1;
        }

        // If moving in x direction doesn't give a solution then
        // move down in y direction
        if (findPath(maze, x, y + 1, solution)) {
            return 1;
        }

        // If none of the above movements work then
        // BACKTRACK: unmark x, y as part of solution path
        solution[x][y] = 0;
        return 0;
    }
    return 0;
}

// Function to solve the maze problem
void solveMaze(int maze[N][N]) {
    int solution[N][N] = { {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0} };

    if (findPath(maze, 0, 0, solution) == 0) {
        printf("No solution exists\n");
    } else {
        printf("Solution path:\n");
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (solution[i][j] == 1) {
                    printf("-> "); // Path taken
                } else {
                    printf("   "); // Not part of path
                }
            }
            printf("\n");
        }
    }
}

int main() {
    // Sample maze (1 is path and 0 is wall)
    int maze[N][N] = { {1, 0, 0, 1, 1},
                       {1, 1, 0, 0, 1},
                       {0, 1, 1, 0, 1},
                       {1, 0, 0, 1, 1},
                       {1, 1, 1, 0, 1} };

    printf("Initial Maze:\n");
    printMaze(maze);

    solveMaze(maze);
    return 0;
}