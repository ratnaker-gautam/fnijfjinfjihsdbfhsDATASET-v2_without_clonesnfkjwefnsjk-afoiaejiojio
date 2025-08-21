//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25
#define START_X 0
#define START_Y 0
#define END_X 24
#define END_Y 24

int maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH] = {0};
int path[HEIGHT][WIDTH] = {0};

void init_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    maze[0][0] = 0;
    maze[HEIGHT - 1][WIDTH - 1] = 0;
}

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int is_valid(int x, int y) {
    return x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH;
}

void dfs(int x, int y) {
    visited[x][y] = 1;
    path[x][y] = 1;

    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};

    int nx, ny;
    for (int i = 0; i < 4; i++) {
        nx = x + dx[i];
        ny = y + dy[i];
        if (is_valid(nx, ny) && maze[nx][ny] == 0 &&!visited[nx][ny]) {
            dfs(nx, ny);
        }
    }
}

void find_path() {
    dfs(START_X, START_Y);
}

int main() {
    srand(time(NULL));
    init_maze();
    print_maze();
    find_path();
    print_maze();
    return 0;
}