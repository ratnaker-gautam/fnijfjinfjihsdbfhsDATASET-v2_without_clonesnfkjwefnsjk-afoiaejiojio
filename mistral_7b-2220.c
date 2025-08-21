//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 50
#define HEIGHT 50

typedef struct {
    int x, y;
} point;

void maze_generate(int **maze, int visited[], point stack[], int top, int x, int y) {
    maze[x][y] = 0;
    visited[x * WIDTH + y] = 1;

    stack[top].x = x;
    stack[top].y = y;
    top++;

    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH && maze[nx][ny] == 1 && visited[nx * WIDTH + ny] == 0) {
            maze_connect(maze, stack, top, nx, ny, dx[i], dy[i]);
        }
    }
}

void maze_connect(int **maze, point stack[], int top, int x, int y, int dx, int dy) {
    maze[x][y] = 0;
    maze[stack[top - 1].x + dx][stack[top - 1].y + dy] = 0;
}

void maze_print(int **maze) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(maze[i][j] == 0 ? "  " : "#");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int **maze = (int **) calloc(WIDTH, sizeof(int *));
    for (int i = 0; i < WIDTH; i++) {
        maze[i] = (int *) calloc(WIDTH, sizeof(int));
    }

    int visited[WIDTH * HEIGHT];
    point stack[WIDTH * HEIGHT];
    int top = -1;

    maze[WIDTH / 2][WIDTH / 2] = 0;
    maze_generate(maze, visited, stack, top, WIDTH / 2, WIDTH / 2);

    maze_print(maze);

    for (int i = 0; i < WIDTH; i++) {
        free(maze[i]);
    }
    free(maze);

    return 0;
}