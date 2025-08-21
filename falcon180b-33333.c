//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

enum {
    WALL,
    PATH,
    VISITED
};

void generateMaze(int maze[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }
    srand(time(NULL));
    int startX = rand() % WIDTH;
    int startY = rand() % HEIGHT;
    maze[startY][startX] = PATH;
    int dirs[4] = {0, 1, 0, -1};
    int dir = rand() % 4;
    while (1) {
        int nx = startX + dirs[dir] * 2;
        int ny = startY + dirs[dir] * 2;
        if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) {
            dir = (dir + 1) % 4;
            continue;
        }
        if (maze[ny][nx] == WALL) {
            maze[ny][nx] = PATH;
            startX = nx;
            startY = ny;
        } else if (maze[ny][nx] == PATH) {
            int nextDir = rand() % 4;
            while (nextDir == dir || nextDir == (dir + 2) % 4) {
                nextDir = rand() % 4;
            }
            dir = nextDir;
        }
        dirs[dir] *= 2;
    }
}

void printMaze(int maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == WALL) {
                printf("#");
            } else if (maze[y][x] == PATH) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

int main() {
    int maze[HEIGHT][WIDTH];
    generateMaze(maze);
    printMaze(maze);
    return 0;
}