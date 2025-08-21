//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5

void printMaze(int maze[N][N], int path[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (path[i][j] == 1) {
                printf(" * ");
            } else if (maze[i][j] == 0) {
                printf(" . ");
            } else {
                printf(" # ");
            }
        }
        printf("\n");
    }
}

bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

bool solveMazeUtil(int maze[N][N], int x, int y, int path[N][N]) {
    // If (x, y) is the bottom-right corner, return true
    if (x == N - 1 && y == N - 1) {
        path[x][y] = 1;
        return true;
    }

    // Check if maze[x][y] is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        path[x][y] = 1;

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, path)) {
            return true;
        }

        // If moving in x direction doesn't lead to a solution,
        // then move down in y direction
        if (solveMazeUtil(maze, x, y + 1, path)) {
            return true;
        }

        // If none of the above movements work, then BACKTRACK
        path[x][y] = 0;
        return false;
    }

    return false;
}

bool solveMaze(int maze[N][N]) {
    int path[N][N] = { { 0 } };

    if (solveMazeUtil(maze, 0, 0, path) == false) {
        printf("No solution exists\n");
        return false;
    }

    printMaze(maze, path);
    return true;
}

int main() {
    int maze[N][N] = {
        { 0, 1, 0, 0, 0 },
        { 0, 1, 0, 1, 0 },
        { 0, 0, 0, 1, 0 },
        { 1, 1, 0, 0, 0 },
        { 0, 1, 1, 1, 0 }
    };

    printf("Maze:\n");
    printMaze(maze, (int [N][N]){{0}});

    printf("\nSolving Maze...\n");
    solveMaze(maze);
    
    return 0;
}