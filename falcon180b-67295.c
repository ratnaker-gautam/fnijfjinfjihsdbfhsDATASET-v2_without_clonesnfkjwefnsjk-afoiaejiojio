//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define WALL '#'
#define PATH '.'

typedef struct {
    int x, y;
} Point;

void generateMaze(char maze[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            maze[i][j] = WALL;
        }
    }
    Point start = {0, rand() % HEIGHT};
    Point end = {WIDTH - 1, rand() % HEIGHT};
    maze[start.y][start.x] = PATH;
    maze[end.y][end.x] = PATH;
    int directions[4] = {0, 1, 0, -1};
    int currentDirection = rand() % 4;
    int x = start.x;
    int y = start.y;
    while (x!= end.x || y!= end.y) {
        int newX = x + directions[currentDirection];
        int newY = y + directions[currentDirection + 1];
        if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && maze[newY][newX] == WALL) {
            maze[(y + newY) / 2][(x + newX) / 2] = PATH;
            x = newX;
            y = newY;
            currentDirection = (currentDirection + 1) % 4;
        } else {
            currentDirection = (currentDirection + 2) % 4;
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char maze[HEIGHT][WIDTH];
    generateMaze(maze);
    printMaze(maze);
    return 0;
}