//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: synchronous
#include <stdio.h>
#include <stdbool.h>

#define N 5

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1) {
                printf("  ");
            } else {
                printf(" *");
            }
        }
        printf("\n");
    }
}

// Function to check if the current position is safe
bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Recursive function to find the maze path
bool findPath(int maze[N][N], int x, int y, int solution[N][N]) {
    // If we reach the bottom right corner, return true
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return true;
    }

    // Check if the current cell is safe
    if (isSafe(maze, x, y)) {
        // Mark the cell as part of the solution path
        solution[x][y] = 1;

        // Move forward in the x direction (down)
        if (findPath(maze, x + 1, y, solution)) {
            return true;
        }

        // Move forward in the y direction (right)
        if (findPath(maze, x, y + 1, solution)) {
            return true;
        }

        // If neither forward nor down work, backtrack
        solution[x][y] = 0;
        return false;
    }
    return false;
}

// Function to solve the maze
void solveMaze(int maze[N][N]) {
    int solution[N][N] = {0};

    if (findPath(maze, 0, 0, solution)) {
        printf("Solution found:\n");
        printMaze(solution);
    } else {
        printf("No solution exists.\n");
    }
}

int main() {
    int maze[N][N] = {
        {1, 0, 0, 0, 0},
        {1, 1, 0, 1, 0},
        {0, 1, 0, 1, 1},
        {0, 1, 0, 0, 0},
        {0, 0, 1, 1, 1}
    };

    printf("Original Maze:\n");
    printMaze(maze);
    solveMaze(maze);

    return 0;
}