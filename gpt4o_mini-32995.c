//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5

int maze[N][N] = {
    {1, 0, 0, 0, 0},
    {1, 1, 0, 1, 1},
    {0, 1, 0, 0, 0},
    {1, 1, 1, 1, 0},
    {0, 0, 0, 1, 1}};

typedef struct {
    int x, y;
} Point;

void printSolution(int sol[N][N]) {
    printf("Solution Path:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", sol[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

bool solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return true;
    }

    if (isSafe(maze, x, y)) {
        sol[x][y] = 1;

        if (solveMazeUtil(maze, x + 1, y, sol)) {
            return true;
        }

        if (solveMazeUtil(maze, x, y + 1, sol)) {
            return true;
        }

        sol[x][y] = 0; // backtrack
    }
    return false;
}

bool solveMaze(int maze[N][N]) {
    int sol[N][N] = {0};

    if (solveMazeUtil(maze, 0, 0, sol) == false) {
        printf("No solution exists\n");
        return false;
    }

    printSolution(sol);
    return true;
}

int main() {
    printf("Maze:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", maze[i][j]);
        }
        printf("\n");
    }

    solveMaze(maze);
    return 0;
}