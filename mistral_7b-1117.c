//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define WIDTH 31
#define HEIGHT 21

typedef struct {
    int x, y;
} Point;

Point start = {1, 1}, end = {WIDTH - 2, HEIGHT - 2};
int maze[WIDTH][HEIGHT];
bool visited[WIDTH][HEIGHT];
int dx[4] = {0, 1, 1, 0}, dy[4] = {1, 0, -1, 1};

void print_maze(void) {
    for (int i = 0; i < WIDTH; ++i) {
        for (int j = 0; j < HEIGHT; ++j) {
            putchar(maze[i][j] == 0 ? '.' : '#');
        }
        putchar('\n');
    }
}

bool is_valid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[x][y] == 0;
}

void dfs(int x, int y) {
    visited[x][y] = true;
    maze[x][y] = 1;

    for (int i = 0; i < 4; ++i) {
        int nx = x + dx[i], ny = y + dy[i];
        if (is_valid(nx, ny)) {
            dfs(nx, ny);
        }
    }
}

int main(void) {
    srand(time(NULL));

    for (int i = 0; i < WIDTH; ++i) {
        for (int j = 0; j < HEIGHT; ++j) {
            maze[i][j] = rand() % 2;
            visited[i][j] = false;
        }
    }

    dfs(start.x, start.y);

    print_maze();

    int x = start.x, y = start.y;
    while (x != end.x || y != end.y) {
        putchar(maze[x][y] == 0 ? ' ' : ' ');
        x += dx[maze[x][y] % 4] * 2, y += dy[maze[x][y] / 4] * 2;
        putchar(maze[x][y] == 0 ? '.' : maze[x][y]);
    }

    putchar('\n');

    return 0;
}