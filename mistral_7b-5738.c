//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#define WIDTH 41
#define HEIGHT 21

typedef struct {
    int x, y;
} point;

bool maze[WIDTH][HEIGHT];
bool visited[WIDTH][HEIGHT];
point stack[WIDTH * HEIGHT / 2];
int top = -1;

void dfs(int x, int y) {
    visited[x][y] = true;
    maze[x][y] = true;

    point next;
    for (int dx = -2; dx <= 2; ++dx) {
        for (int dy = -2; dy <= 2; ++dy) {
            if (dx == 0 && dy == 0) continue;

            next.x = x + dx, next.y = y + dy;
            if (next.x >= 0 && next.x < WIDTH && next.y >= 0 && next.y < HEIGHT &&
                !visited[next.x][next.y] && maze[next.x][next.y]) {
                stack[++top] = next;
                dfs(next.x, next.y);
            }
        }
    }
}

void print_maze(void) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf(maze[x][y] ? "  " : "##");
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            maze[x][y] = true;
            visited[x][y] = false;
        }
    }

    int start_x = rand() % WIDTH, start_y = rand() % HEIGHT;
    maze[start_x][start_y] = false;
    dfs(start_x, start_y);

    print_maze();

    return 0;
}