//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20

bool is_alive(int x, int y, bool grid[WIDTH][HEIGHT]) {
    return grid[x][y];
}

void print_grid(bool grid[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf(is_alive(x, y, grid) ? "#" : ".");
        }
        printf("\n");
    }
}

void next_generation(bool grid[WIDTH][HEIGHT]) {
    bool new_grid[WIDTH][HEIGHT];

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int alive_neighbors = 0;

            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    if (dx == 0 && dy == 0) continue;

                    int nx = x + dx, ny = y + dy;
                    if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) continue;

                    if (is_alive(nx, ny, grid)) ++alive_neighbors;
                }
            }

            new_grid[x][y] = (alive_neighbors == 2 || alive_neighbors == 3) ? true : false;
        }
    }

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            grid[x][y] = new_grid[x][y];
        }
    }
}

int main() {
    srand(time(NULL));

    bool grid[WIDTH][HEIGHT];
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            grid[x][y] = rand() % 2;
        }
    }

    bool paused = false;

    while (!paused) {
        print_grid(grid);
        next_generation(grid);
        usleep(100000);
    }

    return 0;
}