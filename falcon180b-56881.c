//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int top = 0;
int bottom = HEIGHT - 1;
int left = 0;
int right = WIDTH - 1;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    grid[0][0] = 1;
    grid[HEIGHT - 1][WIDTH - 1] = 1;
}

void percolate() {
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (y == 0 || y == HEIGHT - 1) {
            continue;
        }
        if (grid[y - 1][x] == 1) {
            grid[y][x] = 1;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    percolate();
    print_grid();
    return 0;
}