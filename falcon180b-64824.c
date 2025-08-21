//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} Point;

void generateMaze(int maze[WIDTH][HEIGHT], Point start, Point end) {
    int i, j;
    Point current = start;
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    srand(time(NULL));

    while (current.x!= end.x || current.y!= end.y) {
        int direction = rand() % 4;
        current.x += directions[direction][0];
        current.y += directions[direction][1];

        if (current.x < 0 || current.x >= WIDTH || current.y < 0 || current.y >= HEIGHT) {
            current.x -= directions[direction][0];
            current.y -= directions[direction][1];
        }

        maze[current.x][current.y] = 1;
    }
}

void printMaze(int maze[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (maze[i][j] == 1) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    int maze[WIDTH][HEIGHT];
    Point start = {0, 0};
    Point end = {WIDTH - 1, HEIGHT - 1};

    generateMaze(maze, start, end);
    printMaze(maze);

    return 0;
}