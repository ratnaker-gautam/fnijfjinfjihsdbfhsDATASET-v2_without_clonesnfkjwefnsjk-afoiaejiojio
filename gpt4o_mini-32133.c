//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAZE_SIZE 21

#define WALL 'X'
#define PATH ' '
#define VISITED '.'

typedef struct {
    int x;
    int y;
} Point;

char maze[MAZE_SIZE][MAZE_SIZE];

void initializeMaze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (i % 2 == 0 || j % 2 == 0)
                maze[i][j] = WALL;
            else
                maze[i][j] = PATH;
        }
    }
}

void carvePath(int x, int y) {
    int directions[4] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int r = rand() % (4 - i);
        int temp = directions[i];
        directions[i] = directions[r + i];
        directions[r + i] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = directions[i];
        int nx = x, ny = y;

        if (dir == 0) { // Up
            nx -= 2;
            ny -= 0;
        } else if (dir == 1) { // Down
            nx += 2;
            ny -= 0;
        } else if (dir == 2) { // Left
            nx -= 0;
            ny -= 2;
        } else if (dir == 3) { // Right
            nx -= 0;
            ny += 2;
        }

        if (nx > 0 && nx < MAZE_SIZE - 1 && ny > 0 && ny < MAZE_SIZE - 1 && maze[nx][ny] == PATH) {
            maze[nx][ny] = VISITED;
            maze[(x + nx) / 2][(y + ny) / 2] = PATH;
            carvePath(nx, ny);
        }
    }
}

void printMaze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

void createMaze() {
    initializeMaze();
    srand(time(0)); // Seed the random number generator
    maze[1][1] = PATH;
    carvePath(1, 1);
    maze[MAZE_SIZE - 2][MAZE_SIZE - 2] = PATH; // Ensure exit
}

int main() {
    createMaze();
    printMaze();
    return 0;
}