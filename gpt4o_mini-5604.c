//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0
#define N 5  // Size of the maze

void printMaze(int maze[N][N]);
int isSafe(int maze[N][N], int x, int y);
int findPath(int maze[N][N], int x, int y, int path[N][N]);

int main() {
    int maze[N][N] = {
        { 1, 0, 0, 0, 0 },
        { 1, 1, 0, 1, 0 },
        { 0, 1, 0, 1, 0 },
        { 0, 1, 1, 1, 1 },
        { 0, 0, 0, 0, 1 }
    };
    
    int path[N][N] = {0};  // Initializing the path

    printf("Maze:\n");
    printMaze(maze);

    if (findPath(maze, 0, 0, path) == FALSE) {
        printf("No path found.\n");
    } else {
        printf("Path found:\n");
        printMaze(path);
    }
    return 0;
}

void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isSafe(int maze[N][N], int x, int y) {
    // Check if x and y are in the bounds and if it's a valid cell (1)
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

int findPath(int maze[N][N], int x, int y, int path[N][N]) {
    // Check if (x, y) is the destination
    if (x == N - 1 && y == N - 1) {
        path[x][y] = 1;  // Mark the path
        return TRUE;
    }

    // Check if the current position is valid
    if (isSafe(maze, x, y)) {
        path[x][y] = 1;  // Mark the cell as part of the path

        // Move in the right direction: right, down, left, up
        if (findPath(maze, x + 1, y, path) == TRUE) {
            return TRUE;
        }
        if (findPath(maze, x, y + 1, path) == TRUE) {
            return TRUE;
        }
        if (findPath(maze, x - 1, y, path) == TRUE) {
            return TRUE;
        }
        if (findPath(maze, x, y - 1, path) == TRUE) {
            return TRUE;
        }

        // If none of the movements work out, unmark this cell
        path[x][y] = 0;
        return FALSE;
    }
    return FALSE;
}