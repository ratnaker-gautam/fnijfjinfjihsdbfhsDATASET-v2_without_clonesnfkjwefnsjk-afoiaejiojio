//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define WIDTH 21
#define HEIGHT 21
#define WALL 0
#define PATH 1
#define START 2
#define END 3

typedef struct {
    int x, y;
} Point;

bool isValid(int x, int y, int grid[HEIGHT][WIDTH]) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x] != WALL;
}

bool dfs(int x, int y, int grid[HEIGHT][WIDTH], Point stack[HEIGHT * WIDTH], int top) {
    grid[y][x] = PATH;
    stack[top++] = (Point) { x, y };

    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            int nx = x + dx, ny = y + dy;
            if (isValid(nx, ny, grid) && grid[ny][nx] == WALL) {
                if (dfs(nx, ny, grid, stack, top)) {
                    grid[y][x] = PATH;
                    return true;
                }
            }
        }
    }

    if (--top >= 0) {
        Point p = stack[top];
        grid[p.y][p.x] = PATH;
    }

    return false;
}

void print_maze(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            putchar(grid[y][x] == WALL ? '#' : ' ');
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));

    int grid[HEIGHT][WIDTH] = { 0 };
    int start_x = rand() % WIDTH, start_y = rand() % HEIGHT;
    grid[start_y][start_x] = START;

    Point stack[HEIGHT * WIDTH] = { 0 };
    int top = 0;

    if (!dfs(start_x, start_y, grid, stack, top)) {
        fprintf(stderr, "Error: maze generation failed\n");
        return EXIT_FAILURE;
    }

    grid[start_y][start_x] = PATH;
    grid[HEIGHT - 2][WIDTH - 2] = END;

    print_maze(grid);

    return EXIT_SUCCESS;
}