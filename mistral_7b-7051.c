//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 21
#define HEIGHT 11
#define WALL 0
#define PATH 1

typedef struct {
    int x, y;
} Point;

bool is_valid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

void print_maze(int maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf(maze[j][i] == WALL ? "##" : "  ");
        }
        printf("\n");
    }
}

void dfs(int maze[WIDTH][HEIGHT], int x, int y, int visited[WIDTH][HEIGHT]) {
    visited[x][y] = PATH;

    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};

    for (int i = 0; i < 4; ++i) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (is_valid(nx, ny) && maze[nx][ny] == WALL && visited[nx][ny] == WALL) {
            maze[nx][ny] = PATH;
            dfs(maze, nx, ny, visited);
        }
    }
}

int main() {
    srand(time(NULL));

    int maze[WIDTH][HEIGHT] = {0};
    int visited[WIDTH][HEIGHT] = {0};

    int start_x = rand() % WIDTH;
    int start_y = rand() % HEIGHT;
    maze[start_x][start_y] = PATH;

    dfs(maze, start_x, start_y, visited);

    print_maze(maze);

    return 0;
}