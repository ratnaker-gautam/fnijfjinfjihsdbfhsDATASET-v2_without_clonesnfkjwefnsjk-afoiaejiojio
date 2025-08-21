//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define N 5 // Dimension of the maze
#define EMPTY 0
#define WALL 1
#define PATH 2

// Function prototypes
void printMaze(int maze[N][N]);
int isSafe(int maze[N][N], int x, int y);
int solveMaze(int maze[N][N], int x, int y, int sol[N][N]);
void findPath(int maze[N][N]);

int main() {
    int maze[N][N] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 0, 0}
    };

    printf("Original Maze:\n");
    printMaze(maze);

    findPath(maze);

    return 0;
}

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf("W ");
            else
                printf(". ");
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if x, y is valid index for N*N maze
int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == EMPTY);
}

// A utility function to solve the maze problem using backtracking
int solveMaze(int maze[N][N], int x, int y, int sol[N][N]) {
    // If (x, y) is the bottom-right corner of the maze
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return 1;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        sol[x][y] = 1;

        // Move forward in x direction
        if (solveMaze(maze, x + 1, y, sol))
            return 1;

        // If moving in x direction doesn't lead to a solution then
        // move down in y direction
        if (solveMaze(maze, x, y + 1, sol))
            return 1;

        // If none of the above movements work then BACKTRACK
        sol[x][y] = 0;
        return 0;
    }

    return 0;
}

// Function to find and print the path from source to destination
void findPath(int maze[N][N]) {
    int sol[N][N] = { {0} }; // Solution matrix

    if (solveMaze(maze, 0, 0, sol) == 0) {
        printf("No Path Exists\n");
    } else {
        printf("Path Found:\n");
        printMaze(sol);
    }
}