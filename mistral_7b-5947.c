//MISTRAL-7B DATASET v1.0 Category: Pathfinding algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} point;

int grid[WIDTH][HEIGHT];
point start = {0, 0}, end = {9, 9};
int visited[WIDTH][HEIGHT];

void dfs(int x, int y, int curr_dist) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }

    if (x == end.x && y == end.y) {
        visited[x][y] = 1;
        printf("Path found: %d %d\n", x, y);
        return;
    }

    if (visited[x][y] || grid[x][y] > curr_dist) {
        return;
    }

    visited[x][y] = 1;
    dfs(x + 1, y, curr_dist + 1);
    dfs(x - 1, y, curr_dist + 1);
    dfs(x, y + 1, curr_dist + 1);
    dfs(x, y - 1, curr_dist + 1);
}

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = rand() % 10 + 1;
            visited[i][j] = 0;
        }
    }
}

void print_grid() {
    printf("Grid:\n");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", grid[i][j]);
            if (visited[i][j]) {
                putchar('X');
            }
        }
        printf("\n");
    }
}

int main() {
    init_grid();

    printf("Start: %d %d\n", start.x, start.y);
    printf("End: %d %d\n", end.x, end.y);

    dfs(start.x, start.y, 0);

    print_grid();

    return 0;
}