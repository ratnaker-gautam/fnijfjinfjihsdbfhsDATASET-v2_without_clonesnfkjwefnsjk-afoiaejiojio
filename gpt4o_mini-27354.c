//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define N 10  // Size of the maze (N x N)

void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf(" 0 "); // Path
            else if (maze[i][j] == -1)
                printf(" . "); // Visited
            else
                printf(" X "); // Wall
        }
        printf("\n");
    }
}

int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

int solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1; // Reached destination
        return 1;
    }

    if (isSafe(maze, x, y)) {
        sol[x][y] = 1; // Mark this cell as part of solution

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, sol))
            return 1;

        // If moving in x direction didn't work, then move down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol))
            return 1;

        sol[x][y] = 0; // Backtracking
        return 0;
    }

    return 0;
}

int solveMaze(int maze[N][N]) {
    int sol[N][N] = { {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0, 0, 0, 0, 0, 0} };

    if (solveMazeUtil(maze, 0, 0, sol) == 0) {
        printf("Solution doesn't exist\n");
        return 0;
    }

    printMaze(sol);
    return 1;
}

int main() {
    // 0 - Path, 1 - Wall
    int maze[N][N] = { { 1, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
                       { 0, 1, 1, 1, 0, 1, 0, 1, 0, 0 },
                       { 0, 0, 0, 1, 0, 1, 0, 1, 0, 1 },
                       { 0, 1, 1, 1, 0, 0, 0, 0, 0, 1 },
                       { 0, 1, 1, 1, 1, 1, 0, 1, 0, 1 },
                       { 0, 0, 0, 0, 1, 1, 1, 1, 0, 1 },
                       { 0, 1, 1, 0, 1, 0, 0, 0, 0, 1 },
                       { 0, 0, 0, 0, 1, 1, 1, 1, 0, 1 },
                       { 0, 1, 0, 0, 0, 0, 1, 0, 0, 1 },
                       { 0, 1, 1, 1, 0, 1, 1, 1, 1, 0 } };

    printf("Maze:\n");
    printMaze(maze);

    printf("\nSolution:\n");
    solveMaze(maze);
    
    return 0;
}