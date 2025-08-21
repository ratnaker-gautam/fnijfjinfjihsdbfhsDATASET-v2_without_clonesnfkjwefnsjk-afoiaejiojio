//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define WIDTH 64
#define HEIGHT 64

typedef struct {
    int x, y;
} point;

bool is_alive(int grid[HEIGHT][WIDTH], int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return false;
    return grid[y][x];
}

int neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int sum = 0;
    for (int i = y - 1; i <= y + 1; i++) {
        for (int j = x - 1; j <= x + 1; j++) {
            if (i == y && j == x) continue;
            if (!is_alive(grid, j, i)) continue;
            sum++;
        }
    }
    return sum;
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf(is_alive(grid, x, y) ? "#" : ".");
        }
        printf("\n");
    }
}

void update(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH];
    memset(new_grid, 0, sizeof(new_grid));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int live_neighbors = neighbors(grid, x, y);
            if (is_alive(grid, x, y)) {
                if (live_neighbors < 2 || live_neighbors > 3) {
                    new_grid[y][x] = 0;
                } else {
                    new_grid[y][x] = 1;
                }
            } else {
                if (live_neighbors == 3) {
                    new_grid[y][x] = 1;
                }
            }
        }
    }

    memcpy(grid, new_grid, sizeof(new_grid));
}

void run_game_of_life(int grid[HEIGHT][WIDTH]) {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        print_grid(grid);
        update(grid);
        printf("\n");
    }
}

int main() {
    int grid[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2;
        }
    }

    run_game_of_life(grid);

    return 0;
}