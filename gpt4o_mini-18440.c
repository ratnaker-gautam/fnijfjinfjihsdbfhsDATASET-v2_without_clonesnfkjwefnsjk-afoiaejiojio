//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 10

void printMaze(int maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (maze[i][j] == 1)
                printf("█ ");
            else if (maze[i][j] == 2)
                printf("• ");
            else
                printf("  ");
        }
        printf("\n");
    }
}

bool isSafe(int maze[SIZE][SIZE], int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE && maze[x][y] == 0);
}

bool solveMazeUtil(int maze[SIZE][SIZE], int x, int y, int solution[SIZE][SIZE]) {
    if (x == SIZE - 1 && y == SIZE - 1) {
        solution[x][y] = 1;
        return true;
    }

    if (isSafe(maze, x, y)) {
        solution[x][y] = 1;

        if (solveMazeUtil(maze, x + 1, y, solution))
            return true;

        if (solveMazeUtil(maze, x, y + 1, solution))
            return true;

        if (solveMazeUtil(maze, x - 1, y, solution))
            return true;

        if (solveMazeUtil(maze, x, y - 1, solution))
            return true;

        solution[x][y] = 0; // backtrack
        return false;
    }
    return false;
}

void solveMaze(int maze[SIZE][SIZE]) {
    int solution[SIZE][SIZE] = {0};

    if (solveMazeUtil(maze, 0, 0, solution) == false) {
        printf("No solution found.\n");
        return;
    }
    printMaze(solution);
}

int main() {
    int maze[SIZE][SIZE] = {
        {0, 1, 0, 0, 0, 1, 0, 1, 0, 0},
        {0, 1, 0, 1, 1, 1, 0, 1, 1, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {1, 1, 1, 1, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {1, 1, 1, 1, 0, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {1, 1, 1, 1, 1, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    };

    printf("Maze:\n");
    printMaze(maze);
    printf("\nPath from entry to exit (0,0 to 9,9):\n");
    solveMaze(maze);

    return 0;
}