//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define N 10

int maze[N][N] = {
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0},
    {1, 1, 1, 0, 1, 1, 1, 0, 1, 0},
    {0, 0, 1, 0, 0, 0, 1, 0, 1, 1},
    {0, 1, 1, 1, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 1, 1, 1, 1, 1, 1},
    {0, 1, 0, 0, 0, 1, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 0, 1, 1},
    {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 1}
};

void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf("  ");
            else
                printf(". ");
        }
        printf("\n");
    }
}

int isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

int solveMazeUtil(int maze[N][N], int x, int y, int sol[N][N]) {
    if (x == N - 1 && y == N - 1) { // Destination reached
        sol[x][y] = 1;
        return 1;
    }

    if (isSafe(maze, x, y)) {
        sol[x][y] = 1; // Mark cell as part of solution

        // Move forward in x direction
        if (solveMazeUtil(maze, x + 1, y, sol))
            return 1;

        // If moving in x direction doesn't work, move down in y direction
        if (solveMazeUtil(maze, x, y + 1, sol))
            return 1;

        // If neither direction worked, backtrack
        sol[x][y] = 0;
        return 0;
    }

    return 0; // If not safe
}

void solveMaze(int maze[N][N]) {
    int sol[N][N] = { {0} }; // Solution matrix initialized to 0

    if (solveMazeUtil(maze, 0, 0, sol) == 0) {
        printf("No solution exists\n");
    } else {
        printf("Solution path is:\n");
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (sol[i][j] == 1)
                    printf(" *");
                else if (maze[i][j] == 1)
                    printf("  ");
                else
                    printf(" .");
            }
            printf("\n");
        }
    }
}

int main() {
    printf("Original Maze:\n");
    printMaze(maze);
    
    solveMaze(maze);
    return 0;
}