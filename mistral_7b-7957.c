//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define WIDTH 21
#define HEIGHT 11

typedef struct {
    int x, y;
} point;

void maze_generate(int **maze, int w, int h, int x, int y) {
    maze[x][y] = 0;

    point directions[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i].x;
        int ny = y + directions[i].y;

        if (nx >= 0 && nx < w && ny >= 0 && ny < h && maze[nx][ny] == 1) {
            maze_generate(maze, w, h, nx, ny);
            maze[x][y] = maze[nx][ny] = 0;
        }
    }
}

int main() {
    srand(time(NULL));

    int **maze = malloc(WIDTH * sizeof(int *));
    for (int i = 0; i < WIDTH; i++) {
        maze[i] = calloc(HEIGHT, sizeof(int));
    }

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    maze_generate(maze, WIDTH, HEIGHT, rand() % WIDTH, rand() % HEIGHT);

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (maze[i][j] == 0) {
                printf("  ");
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }

    free_2d_int(maze, WIDTH);

    return 0;
}

void free_2d_int(int **arr, int n) {
    for (int i = 0; i < n; i++) {
        free(arr[i]);
    }
    free(arr);
}