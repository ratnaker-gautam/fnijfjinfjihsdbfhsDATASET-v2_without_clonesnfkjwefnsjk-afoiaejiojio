//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 5000

int grid[HEIGHT][WIDTH];
int top = 0;
int bottom = 0;
int left = 0;
int right = 0;

void init() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
    top = HEIGHT - 1;
    bottom = 0;
    left = 0;
    right = WIDTH - 1;
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        if (grid[y][x] == 0) {
            grid[y][x] = 1;
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    percolate();
    draw();
    return 0;
}