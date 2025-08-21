//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define M 5

#define PATH '.'
#define WALL '#'
#define START 'S'
#define END 'E'

void printMaze(char maze[N][M]);
int isSafe(int x, int y, char maze[N][M]);
int solveMaze(char maze[N][M], int x, int y, int *found);
void markPath(char maze[N][M], int x, int y);

int main() {
    char maze[N][M] = {
        {START, PATH, WALL, PATH, END},
        {WALL, PATH, WALL, PATH, WALL},
        {PATH, PATH, PATH, PATH, WALL},
        {WALL, WALL, WALL, PATH, WALL},
        {PATH, PATH, WALL, PATH, PATH},
    };

    printf("Original Maze:\n");
    printMaze(maze);

    int found = 0;
    if (solveMaze(maze, 0, 0, &found)) {
        printf("Path found:\n");
        printMaze(maze);
    } else {
        printf("No path found.\n");
    }

    return 0;
}

void printMaze(char maze[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isSafe(int x, int y, char maze[N][M]) {
    return (x >= 0 && x < N && y >= 0 && y < M && (maze[x][y] == PATH || maze[x][y] == END));
}

int solveMaze(char maze[N][M], int x, int y, int *found) {
    if (maze[x][y] == END) {
        return 1;
    }

    if (isSafe(x, y, maze)) {
        markPath(maze, x, y);

        if (solveMaze(maze, x + 1, y, found)) return 1; // Move Down
        if (solveMaze(maze, x, y + 1, found)) return 1; // Move Right
        if (solveMaze(maze, x - 1, y, found)) return 1; // Move Up
        if (solveMaze(maze, x, y - 1, found)) return 1; // Move Left

        markPath(maze, x, y); // Unmark if not a solution
        return 0; // Backtrack
    }

    return 0; // Not a valid path
}

void markPath(char maze[N][M], int x, int y) {
    if (maze[x][y] != START && maze[x][y] != END) {
        maze[x][y] = (maze[x][y] == PATH) ? '+' : maze[x][y]; // Mark as part of the path
    }
}