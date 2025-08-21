//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define N 10
#define M 10

int maze[N][M] = {
    {1, 1, 1, 1, 0, 1, 1, 1, 0, 1},
    {0, 0, 1, 0, 0, 0, 1, 0, 0, 1},
    {1, 0, 1, 1, 1, 0, 1, 1, 1, 1},
    {1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 1, 1, 0, 1, 1, 1, 1, 0, 1},
    {0, 0, 0, 0, 0, 0, 1, 0, 0, 1},
    {1, 1, 1, 1, 1, 0, 1, 1, 0, 1},
    {1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 1, 0, 1}
};

#define PATH 'P'
#define VISITED 'V'
#define EMPTY 'E'
#define BLOCKED 'B'

void printMaze(char mazeRepresentation[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%c ", mazeRepresentation[i][j]);
        }
        printf("\n");
    }
}

int isSafe(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < M && maze[x][y] == 1);
}

int findPath(int x, int y, int exitX, int exitY, char mazeRepresentation[N][M]) {
    if (x == exitX && y == exitY) {
        mazeRepresentation[x][y] = PATH;
        return 1;
    }
    
    if (isSafe(x, y)) {
        mazeRepresentation[x][y] = PATH;

        // Move Right
        if (findPath(x, y + 1, exitX, exitY, mazeRepresentation)) {
            return 1;
        }

        // Move Down
        if (findPath(x + 1, y, exitX, exitY, mazeRepresentation)) {
            return 1;
        }

        // Move Left
        if (findPath(x, y - 1, exitX, exitY, mazeRepresentation)) {
            return 1;
        }

        // Move Up
        if (findPath(x - 1, y, exitX, exitY, mazeRepresentation)) {
            return 1;
        }

        mazeRepresentation[x][y] = EMPTY; // Backtrack
    }
    return 0;
}

void initializeMazeRepresentation(char mazeRepresentation[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            mazeRepresentation[i][j] = maze[i][j] == 1 ? EMPTY : BLOCKED;
        }
    }
}

int main() {
    char mazeRepresentation[N][M];
    initializeMazeRepresentation(mazeRepresentation);

    int startX = 0, startY = 1;
    int exitX = 9, exitY = 9;

    if (findPath(startX, startY, exitX, exitY, mazeRepresentation)) {
        printf("Path found:\n");
    } else {
        printf("No path found.\n");
    }

    printMaze(mazeRepresentation);

    return 0;
}