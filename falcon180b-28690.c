//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11
#define WALL '#'
#define PATH''
#define ENTRANCE 'E'
#define EXIT 'X'
#define DEPTH_LIMIT 10

int maze[HEIGHT][WIDTH];
int startX, startY, endX, endY;

void generateMaze(int x, int y) {
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int count = 0;

    while (count < DEPTH_LIMIT) {
        int dir = rand() % 4;
        int nx = x + directions[dir][0];
        int ny = y + directions[dir][1];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == WALL) {
            maze[y][x] |= (1 << dir);
            maze[ny][nx] |= (1 << (dir + 2));
            generateMaze(nx, ny);
            count++;
        }
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }

    generateMaze(0, 0);

    startX = rand() % WIDTH;
    startY = rand() % HEIGHT;

    while (maze[startY][startX]!= (WALL | (1 << 0))) {
        startX = rand() % WIDTH;
        startY = rand() % HEIGHT;
    }

    endX = rand() % WIDTH;
    endY = rand() % HEIGHT;

    while (maze[endY][endX]!= (WALL | (1 << 0))) {
        endX = rand() % WIDTH;
        endY = rand() % HEIGHT;
    }

    maze[startY][startX] |= (1 << 0);
    maze[endY][endX] |= (1 << 0);

    printMaze();

    return 0;
}