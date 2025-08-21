//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define ROWS 10
#define COLS 10
#define DEPTH 3

typedef struct {
    int x, y, z;
} point;

bool is_valid(int maze[ROWS][COLS][DEPTH], point curr, point next) {
    if (next.x >= 0 && next.x < COLS && next.y >= 0 && next.y < ROWS && next.z >= 0 && next.z < DEPTH) {
        if (maze[next.y][next.x][next.z] == 0) {
            return true;
        }
    }
    return false;
}

void dfs(int maze[ROWS][COLS][DEPTH], point curr, int visited[ROWS][COLS][DEPTH], int depth) {
    visited[curr.y][curr.x][curr.z] = depth;
    printf("(%d, %d, %d) visited at depth %d\n", curr.x, curr.y, curr.z, depth);

    point next;
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            for (int dz = -1; dz <= 1; ++dz) {
                next.x = curr.x + dx;
                next.y = curr.y + dy;
                next.z = curr.z + dz;
                if (is_valid(maze, curr, next)) {
                    dfs(maze, next, visited, depth + 1);
                }
            }
        }
    }
}

int main() {
    int maze[ROWS][COLS][DEPTH];
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            for (int k = 0; k < DEPTH; ++k) {
                maze[i][j][k] = rand() % 2;
                printf("%d ", maze[i][j][k]);
            }
            printf("\n");
        }
        printf("\n");
    }

    srand(time(NULL));
    point start = { 0, 0, 0 };
    int visited[ROWS][COLS][DEPTH] = { 0 };

    printf("\nStarting DFS from (%d, %d, %d)\n", start.x, start.y, start.z);
    dfs(maze, start, visited, 0);

    return 0;
}