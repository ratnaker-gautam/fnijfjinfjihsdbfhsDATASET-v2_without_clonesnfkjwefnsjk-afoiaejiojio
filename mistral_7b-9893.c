//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
#define WIDTH 21
#define HEIGHT 21
#define MAZE_SIZE (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} Point;

static bool maze[WIDTH][HEIGHT];
static Point stack[MAZE_SIZE];
static int top = 0;

void initMaze() {
    int i, j;

    for (i = 0; i < WIDTH; ++i) {
        for (j = 0; j < HEIGHT; ++j) {
            maze[i][j] = true;
        }
    }

    maze[0][0] = false;
    stack[top++] = (Point){0, 0};

    while (top > 0) {
        Point current = stack[--top];

        if (current.x > 0 && !maze[current.x - 1][current.y] && rand() % 2 == 0) {
            maze[current.x - 1][current.y] = false;
            maze[current.x][current.y] = true;
            stack[top++] = (Point){current.x - 1, current.y};
        }

        if (current.x < WIDTH - 1 && !maze[current.x + 1][current.y] && rand() % 2 == 0) {
            maze[current.x + 1][current.y] = false;
            maze[current.x][current.y] = true;
            stack[top++] = (Point){current.x + 1, current.y};
        }

        if (current.y > 0 && !maze[current.x][current.y - 1] && rand() % 2 == 0) {
            maze[current.x][current.y - 1] = false;
            maze[current.x][current.y] = true;
            stack[top++] = (Point){current.x, current.y - 1};
        }

        if (current.y < HEIGHT - 1 && !maze[current.x][current.y + 1] && rand() % 2 == 0) {
            maze[current.x][current.y + 1] = false;
            maze[current.x][current.y] = true;
            stack[top++] = (Point){current.x, current.y + 1};
        }
    }
}

void printMaze() {
    int i, j;

    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            printf(maze[j][i] ? "#" : " ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    initMaze();
    printMaze();

    return 0;
}