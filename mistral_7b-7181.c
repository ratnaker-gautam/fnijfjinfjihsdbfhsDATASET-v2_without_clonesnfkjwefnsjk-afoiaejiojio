//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x, y;
} point;

bool maze[WIDTH][HEIGHT];
point stack[WIDTH * HEIGHT];
int top = 0;

point start = {0, 0};
point end = {WIDTH - 1, HEIGHT - 1};

void dfs(int x, int y) {
    maze[x][y] = true;
    point current = {x, y};
    stack[top++] = current;

    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !maze[nx][ny]) {
            dfs(nx, ny);
            maze[x][y] = true; // connect current cell with the visited one
        }
    }
}

void print_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf(maze[i][j] ? "  " : "##");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = false;
        }
    }

    dfs(start.x, start.y);
    print_maze();

    return 0;
}