//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define WIDTH 80
#define HEIGHT 25
#define ITERATIONS 1000

typedef unsigned char cell_t;

cell_t grid[HEIGHT][WIDTH];

void init_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = (rand() % 2);
        }
    }
}

void print_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[y][x] ? '#' : '.');
        }
        printf("\n");
    }
    printf("\n");
}

int count_neighbours(int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) {
                continue;
            }
            int nx = x + dx;
            int ny = y + dy;
            if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) {
                continue;
            }
            count += grid[ny][nx];
        }
    }
    return count;
}

void update_grid() {
    cell_t new_grid[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbours = count_neighbours(x, y);
            if (grid[y][x]) {
                new_grid[y][x] = (neighbours == 2 || neighbours == 3);
            } else {
                new_grid[y][x] = (neighbours == 3);
            }
        }
    }
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = new_grid[y][x];
        }
    }
}

int main(void) {
    init_grid();
    print_grid();
    for (int i = 0; i < ITERATIONS; i++) {
        update_grid();
        print_grid();
    }
    return 0;
}