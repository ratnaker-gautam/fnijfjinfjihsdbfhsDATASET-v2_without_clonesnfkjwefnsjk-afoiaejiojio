//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define P 0.5
#define BLOCKED 0
#define OPEN 1
#define FULL 2

void init_grid(int grid[HEIGHT][WIDTH], int top, int bottom, int left, int right) {
    int i, j;
    for (i = top; i <= bottom; i++) {
        for (j = left; j <= right; j++) {
            grid[i][j] = BLOCKED;
        }
    }
}

void add_water(int grid[HEIGHT][WIDTH], int x, int y) {
    if (grid[y][x] == BLOCKED) {
        grid[y][x] = FULL;
    }
}

void percolate(int grid[HEIGHT][WIDTH], int top, int bottom, int left, int right) {
    int i, j;
    for (i = top; i <= bottom; i++) {
        for (j = left; j <= right; j++) {
            if (grid[i][j] == FULL) {
                if (i > 0 && grid[i - 1][j] == OPEN) {
                    grid[i - 1][j] = FULL;
                }
                if (i < HEIGHT - 1 && grid[i + 1][j] == OPEN) {
                    grid[i + 1][j] = FULL;
                }
                if (j > 0 && grid[i][j - 1] == OPEN) {
                    grid[i][j - 1] = FULL;
                }
                if (j < WIDTH - 1 && grid[i][j + 1] == OPEN) {
                    grid[i][j + 1] = FULL;
                }
            }
        }
    }
}

int main() {
    int grid[HEIGHT][WIDTH];
    int top = 0, bottom = HEIGHT - 1, left = 0, right = WIDTH - 1;
    srand(time(NULL));
    init_grid(grid, top, bottom, left, right);
    int count = 0;
    while (count < 10) {
        int x = rand() % (right - left + 1) + left;
        int y = rand() % (bottom - top + 1) + top;
        if (grid[y][x] == BLOCKED) {
            add_water(grid, x, y);
            count++;
        }
    }
    percolate(grid, top, bottom, left, right);
    printf("Percolation complete!\n");
    return 0;
}