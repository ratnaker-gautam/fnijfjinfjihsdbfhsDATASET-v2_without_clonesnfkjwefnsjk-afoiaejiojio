//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 50
#define HEIGHT 50

typedef struct {
    int x, y;
} Point;

void generateMaze(int maze[HEIGHT][WIDTH]) {
    int i, j;
    Point start = {0, 0};
    Point end = {HEIGHT - 1, WIDTH - 1};

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }

    maze[start.y][start.x] = 0;
    maze[end.y][end.x] = 0;

    int dx[] = {0, 1, 0, -1};
    int dy[] = {-1, 0, 1, 0};

    srand(time(NULL));
    int randIndex;

    while (maze[end.y][end.x] == 1) {
        randIndex = rand() % 4;
        int newX = end.x + dx[randIndex];
        int newY = end.y + dy[randIndex];

        if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT &&
            maze[newY][newX] == 1) {
            maze[newY][newX] = 0;
            maze[end.y][end.x] = 0;
            end.x = newX;
            end.y = newY;
        }
    }
}

void printMaze(int maze[HEIGHT][WIDTH]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("X ");
            } else {
                printf("  ");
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