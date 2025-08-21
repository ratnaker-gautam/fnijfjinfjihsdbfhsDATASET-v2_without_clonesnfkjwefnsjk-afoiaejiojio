//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL 0
#define PATH 1

typedef struct { int x, y; } point;

bool in_bounds(int x, int y) { return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT; }
void print_maze(int maze[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            putchar(maze[x][y] == WALL ? '#' : ' ');
        }
        putchar('\n');
    }
}

bool dfs(int maze[WIDTH][HEIGHT], int x, int y, int visited[WIDTH][HEIGHT]) {
    visited[x][y] = true;
    point next[4] = {{x + 1, y}, {x - 1, y}, {x, y + 1}, {x, y - 1}};
    for (int i = 0; i < 4; ++i) {
        int nx = next[i].x;
        int ny = next[i].y;
        if (maze[nx][ny] == PATH && !visited[nx][ny]) {
            maze[x][y] = PATH;
            if (dfs(maze, nx, ny, visited)) return true;
        }
    }
    visited[x][y] = false;
    return false;
}

void generate_maze(int maze[WIDTH][HEIGHT]) {
    int visited[WIDTH][HEIGHT] = { false };
    srand(time(NULL));
    maze[WIDTH / 2][HEIGHT / 2] = PATH;
    int start_x = WIDTH / 2, start_y = HEIGHT / 2;
    visited[start_x][start_y] = true;
    dfs(maze, start_x, start_y, visited);
}

int main() {
    int maze[WIDTH][HEIGHT];
    generate_maze(maze);
    printf("Generated maze:\n");
    print_maze(maze);
    return 0;
}