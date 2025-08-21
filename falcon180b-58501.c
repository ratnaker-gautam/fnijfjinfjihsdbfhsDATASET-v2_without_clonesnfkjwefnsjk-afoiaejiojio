//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000

int grid[HEIGHT][WIDTH];
int drops = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = 0;
        }
    }
}

void percolate() {
    int x, y;
    for (int i = 0; i < drops; ++i) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        if (grid[y][x] == 0) {
            grid[y][x] = 1;
            if (y > 0 && grid[y - 1][x] == 1) {
                grid[y][x] = 2;
            }
            if (x > 0 && grid[y][x - 1] == 1) {
                grid[y][x] = 2;
            }
            if (y < HEIGHT - 1 && grid[y + 1][x] == 1) {
                grid[y][x] = 2;
            }
            if (x < WIDTH - 1 && grid[y][x + 1] == 1) {
                grid[y][x] = 2;
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (grid[i][j] == 0) {
                printf(".");
            } else if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf("X");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    for (int i = 0; i < DROPS; ++i) {
        percolate();
    }
    print_grid();
    return 0;
}