//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5 // Maze size

void printMaze(int maze[N][N]);
bool isSafe(int maze[N][N], int x, int y);
bool solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]);

int main() {
    // A sample maze - 0 is the path, 1 is the wall
    int maze[N][N] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {1, 1, 0, 0, 0},
        {0, 0, 0, 1, 0}
    };

    int solution[N][N] = {0};

    if (solveMazeUtil(maze, 0, 0, solution) == false) {
        printf("No solution exists.\n");
    } else {
        printMaze(solution);
    }

    return 0;
}

void printMaze(int maze[N][N]) {
    printf("The path through the maze is:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 0) {
                printf(" . "); // Path
            } else {
                printf(" # "); // Wall
            }
        }
        printf("\n");
    }
}

bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0);
}

bool solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1; // Mark the solution path
        return true;
    }

    if (isSafe(maze, x, y) == true) {
        solution[x][y] = 1; // Mark as part of solution

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, solution) == true) {
            return true;
        }

        // If moving in x doesn't lead to a solution then move down in y direction
        if (solveMazeUtil(maze, x, y + 1, solution) == true) {
            return true;
        }

        // If none of the above movements work then BACKTRACK
        solution[x][y] = 0; // Unmark this cell
        return false;
    }

    return false;
}