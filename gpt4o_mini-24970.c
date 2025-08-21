//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

enum Cell {
    WALL = '#',
    PATH = ' '
};

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }
}

void carveMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    int dx[4] = {0, 2, 0, -2};
    int dy[4] = {2, 0, -2, 0};
    int dir, temp;

    // Shuffle the directions
    for (int i = 0; i < 4; i++) {
        dir = rand() % 4;
        temp = dx[i];
        dx[i] = dx[dir];
        dx[dir] = temp;

        temp = dy[i];
        dy[i] = dy[dir];
        dy[dir] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx > 0 && ny > 0 && nx < WIDTH && ny < HEIGHT && maze[ny][nx] == WALL) {
            maze[ny][nx] = PATH;
            maze[y + dy[i] / 2][x + dx[i] / 2] = PATH;
            carveMaze(maze, nx, ny);
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];

    initializeMaze(maze);

    // Start carving from the first cell
    maze[1][1] = PATH;
    carveMaze(maze, 1, 1);

    printMaze(maze);

    return 0;
}