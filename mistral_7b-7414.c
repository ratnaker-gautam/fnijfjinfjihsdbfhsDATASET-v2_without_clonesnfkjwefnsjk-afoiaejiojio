//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} Point;

void print_maze(int maze[WIDTH][HEIGHT]);
void dfs(int maze[WIDTH][HEIGHT], int x, int y);

int main() {
    srand(time(NULL));

    int maze[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = 1;
        }
    }

    Point start = {1, 1};
    maze[start.x][start.y] = 0;
    dfs(maze, start.x, start.y);

    print_maze(maze);

    return 0;
}

void print_maze(int maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf(maze[i][j] == 0 ? "  " : "##");
        }
        printf("\n");
    }
}

void dfs(int maze[WIDTH][HEIGHT], int x, int y) {
    int dirs[4][2] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};

    maze[x][y] = 0;

    for (int i = 0; i < 4; i++) {
        int dx = x + dirs[i][0];
        int dy = y + dirs[i][1];

        if (dx >= 0 && dx < WIDTH && dy >= 0 && dy < HEIGHT && maze[dx][dy] == 1) {
            maze[dx][dy] = 0;
            dfs(maze, dx, dy);
        }
    }
}