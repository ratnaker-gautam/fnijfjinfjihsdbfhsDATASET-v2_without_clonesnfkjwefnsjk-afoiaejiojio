//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5
#define EMPTY 0
#define WALL 1
#define PATH 2

void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == WALL) {
                printf("█ ");
            } else if (maze[i][j] == PATH) {
                printf(". ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == EMPTY);
}

bool findPathUtil(int maze[N][N], int x, int y) {
    if (x == N - 1 && y == N - 1) {
        maze[x][y] = PATH; 
        return true;
    }

    if (isSafe(maze, x, y)) {
        maze[x][y] = PATH; 

        if (findPathUtil(maze, x + 1, y)) {
            return true; 
        }
        if (findPathUtil(maze, x, y + 1)) {
            return true; 
        }
        if (findPathUtil(maze, x - 1, y)) {
            return true; 
        }
        if (findPathUtil(maze, x, y - 1)) {
            return true; 
        }

        maze[x][y] = EMPTY; 
    }

    return false; 
}

void findMazeRoute(int maze[N][N]) {
    if (findPathUtil(maze, 0, 0) == false) {
        printf("No path found\n");
        return;
    }
    printf("Path through the maze:\n");
    printMaze(maze);
}

int main() {
    int maze[N][N] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {1, 1, 0, 1, 1},
        {0, 0, 0, 0, 0}
    };

    printf("Initial Maze:\n");
    printMaze(maze);

    findMazeRoute(maze);

    return 0;
}