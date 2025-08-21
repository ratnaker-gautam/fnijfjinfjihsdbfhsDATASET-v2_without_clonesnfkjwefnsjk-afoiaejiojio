//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define DROPS 100
#define THRESHOLD 0.5

int grid[HEIGHT][WIDTH];
int drops;
double threshold;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
    drops = 0;
    threshold = THRESHOLD;
}

void drop() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    if (y == 0) {
        grid[0][x] = 1;
    } else if (grid[y - 1][x] == 1) {
        grid[y][x] = 1;
    }
}

void percolate() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i - 1][j] == 1) {
                    grid[i][j] = 2;
                } else if (j > 0 && grid[i][j - 1] == 1) {
                    grid[i][j] = 2;
                }
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 0) {
                printf(".");
            } else if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf("Y");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    for (int i = 0; i < DROPS; i++) {
        drop();
    }
    percolate();
    print_grid();
    return 0;
}