//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL 0
#define PATH 1
#define VISITED 2
#define SIZE (WIDTH * HEIGHT)

int maze[WIDTH][HEIGHT];
int x_start, y_start;

void print_maze() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf(maze[j][i] == WALL ? "##" :
                   maze[j][i] == PATH ? "  " : " V");
        }
        printf("\n");
    }
}

void dfs(int x, int y) {
    int directions[8][2] = {
        {-2, -2}, {-2, 2}, {2, -2}, {2, 2},
        {-2, 0}, {0, -2}, {0, 2}, {2, 0}
    };

    int i, nx, ny;

    maze[x][y] = VISITED;

    if (x_start == x && y_start == y) {
        maze[x_start][y_start] = PATH;
        print_maze();
        return;
    }

    for (i = 0; i < 8; i++) {
        nx = x + directions[i][0];
        ny = y + directions[i][1];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT &&
            maze[nx][ny] == WALL) {
            maze[nx][ny] = PATH;
            dfs(nx, ny);
        }
    }
}

int main() {
    srand(time(NULL));

    int i;

    memset(maze, WALL, SIZE * sizeof(int));

    do {
        x_start = rand() % WIDTH;
        y_start = rand() % HEIGHT;
    } while (maze[x_start][y_start] != WALL);

    maze[x_start][y_start] = PATH;

    dfs(x_start, y_start);
    print_maze();

    return 0;
}