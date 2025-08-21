//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10

bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

void printSolution(int solution[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", solution[i][j]);
        }
        printf("\n");
    }
}

bool solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return true;
    }

    if (isSafe(maze, x, y)) {
        solution[x][y] = 1;

        if (solveMazeUtil(maze, x + 1, y, solution)) {
            return true;
        }

        if (solveMazeUtil(maze, x, y + 1, solution)) {
            return true;
        }

        solution[x][y] = 0; // backtrack
    }

    return false;
}

bool solveMaze(int maze[N][N]) {
    int solution[N][N] = { { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                           { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } };

    if (solveMazeUtil(maze, 0, 0, solution)) {
        printSolution(solution);
        return true;
    }

    printf("Solution doesn't exist");
    return false;
}

int main() {
    int maze[N][N] = { { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                       { 1, 1, 0, 1, 1, 1, 0, 0, 0, 0 },
                       { 0, 1, 0, 0, 0, 1, 0, 1, 0, 0 },
                       { 0, 1, 1, 1, 0, 1, 0, 1, 1, 0 },
                       { 0, 0, 0, 0, 1, 0, 0, 0, 1, 0 },
                       { 0, 1, 1, 0, 1, 1, 1, 1, 1, 0 },
                       { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                       { 0, 1, 1, 1, 1, 1, 1, 1, 0, 1 },
                       { 0, 0, 0, 0, 0, 0, 0, 1, 0, 1 },
                       { 0, 1, 1, 1, 1, 0, 0, 0, 0, 1 } };

    solveMaze(maze);
    return 0;
}