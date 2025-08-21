//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define N 5  // Number of rows
#define M 5  // Number of columns

void displayMaze(int maze[N][M]);
int isSafe(int maze[N][M], int x, int y);
int findPath(int maze[N][M], int sol[N][M], int x, int y);
void printSolution(int sol[N][M]);

int main() {
    int maze[N][M] = {
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 1},
        {1, 0, 0, 0, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 1, 0}
    };

    printf("Maze:\n");
    displayMaze(maze);

    int sol[N][M] = { {0, 0, 0, 0, 0}, 
                      {0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0},
                      {0, 0, 0, 0, 0} };

    if (findPath(maze, sol, 0, 0)) {
        printf("Path found:\n");
        printSolution(sol);
    } else {
        printf("No path found.\n");
    }

    return 0;
}

void displayMaze(int maze[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

int isSafe(int maze[N][M], int x, int y) {
    // Check if x and y are within the maze bounds and value is 0 (path)
    return (x >= 0 && x < N && y >= 0 && y < M && maze[x][y] == 0);
}

int findPath(int maze[N][M], int sol[N][M], int x, int y) {
    // If (x, y) is the destination, mark it and return true
    if (x == N - 1 && y == M - 1) {
        sol[x][y] = 1;
        return 1;
    }

    // Check if current position is valid
    if (isSafe(maze, x, y)) {
        // Mark x, y as part of solution path
        sol[x][y] = 1;

        // Move forward in x direction
        if (findPath(maze, sol, x + 1, y)) return 1;

        // If moving in x direction doesn't lead to a solution, move down in y direction
        if (findPath(maze, sol, x, y + 1)) return 1;

        // Move back, unmark x, y as part of solution path
        sol[x][y] = 0;
        return 0;
    }
    return 0;
}

void printSolution(int sol[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", sol[i][j]);
        }
        printf("\n");
    }
}