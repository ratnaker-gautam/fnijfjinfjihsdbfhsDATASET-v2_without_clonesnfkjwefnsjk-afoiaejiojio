//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define WIDTH 21
#define HEIGHT 11
#define START_X 1
#define START_Y 1
#define END_X 20
#define END_Y 10

typedef struct {
    int x, y;
} Point;

bool isValid(int maze[HEIGHT][WIDTH], int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[y][x] != 0;
}

void dfs(int maze[HEIGHT][WIDTH], int visited[HEIGHT][WIDTH], int x, int y) {
    visited[y][x] = 1;
    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};

    for (int i = 0; i < 4; ++i) {
        int nx = x + dx[i], ny = y + dy[i];
        if (isValid(maze, nx, ny) && maze[ny][nx] != visited[ny][nx]) {
            maze[ny][nx] = visited[ny][nx];
            dfs(maze, visited, nx, ny);
        }
    }
}

void printMaze(int maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x)
            printf(maze[y][x] == 0 ? "  " : " %c ", maze[y][x] + 'A' - 1);
        printf("\n");
    }
}

int main() {
    int maze[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; ++y)
        for (int x = 0; x < WIDTH; ++x)
            maze[y][x] = x == START_X && y == START_Y ? 0 : 1;

    int visited[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; ++y)
        for (int x = 0; x < WIDTH; ++x)
            visited[y][x] = 0;

    dfs(maze, visited, START_X, START_Y);

    printf("Solution:\n");
    printMaze(maze);

    return 0;
}