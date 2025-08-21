//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define WIDTH 31
#define HEIGHT 31

typedef struct {
    int x, y;
} pos_t;

bool in_bounds(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

void print_maze(int maze[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[x][y] == 0 ? ' ' : '#');
        }
        putchar('\n');
    }
}

void carve_maze(int maze[WIDTH][HEIGHT], int x, int y) {
    maze[x][y] = 1;

    int dx[4] = {-1, 1, 1, -1};
    int dy[4] = {-1, -1, 1, 1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (in_bounds(nx, ny) && maze[nx][ny] == 0) {
            carve_maze(maze, nx, ny);
        }
    }
}

int main() {
    srand(time(NULL));
    int maze[WIDTH][HEIGHT];

    // Initialize maze with walls
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[x][y] = 0;
        }
    }

    // Set start and end points
    maze[1][1] = 1;
    maze[WIDTH - 2][HEIGHT - 2] = 1;

    // Carve maze recursively
    carve_maze(maze, 1, 1);

    // Print maze
    print_maze(maze);

    return 0;
}