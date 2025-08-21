//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 41
#define HEIGHT 21
#define WALL 0
#define PATH 1

typedef struct {
    int x, y;
} Point;

void print_maze(int maze[][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf(maze[i][j] == WALL ? "#" : " ");
        }
        printf("\n");
    }
}

void randomize_maze(int maze[][WIDTH]) {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            maze[i][j] = WALL;
        }
    }

    Point stack[WIDTH * HEIGHT / 2];
    int top = 0;

    maze[1][1] = PATH;

    stack[top++].x = 1;
    stack[top++].y = 1;

    while (top > 0) {
        int x = stack[top - 1].x;
        int y = stack[top - 1].y;

        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};

        for (int i = 0; i < 4; ++i) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == WALL) {
                maze[y + dy[i]][x + dx[i]] = PATH;
                maze[ny][nx] = PATH;

                stack[top++].x = nx;
                stack[top++].y = ny;
            }
        }
    }
}

int main() {
    int maze[HEIGHT][WIDTH];

    randomize_maze(maze);
    print_maze(maze);

    return 0;
}