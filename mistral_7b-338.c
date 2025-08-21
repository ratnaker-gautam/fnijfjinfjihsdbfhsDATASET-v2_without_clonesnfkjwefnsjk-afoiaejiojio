//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 21

typedef struct {
    int x, y;
} point;

char maze[HEIGHT][WIDTH];
point stack[WIDTH * HEIGHT / 2];
int top = 0;

void dfs(int x, int y) {
    maze[y][x] = ' ';
    point p = {x, y};
    stack[top++] = p;

    for (int dx = -2; dx <= 2; dx += 2) {
        for (int dy = -2; dy <= 2; dy += 2) {
            if (dx || dy) {
                int nx = x + dx, ny = y + dy;

                if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT &&
                    maze[ny][nx] != ' ') {
                    dfs(nx, ny);
                }
            }
        }
    }
}

void generate_maze(int x, int y) {
    srand(time(NULL));

    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        maze[i / WIDTH][i % WIDTH] = '#';
    }

    maze[x][y] = 'S';

    dfs(x, y);

    maze[HEIGHT - 1][WIDTH - 1] = 'E';
}

int main() {
    generate_maze(rand() % WIDTH, rand() % HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
            if (x < WIDTH - 1)
                putchar(' ');
        }
        putchar('\n');
    }

    return 0;
}