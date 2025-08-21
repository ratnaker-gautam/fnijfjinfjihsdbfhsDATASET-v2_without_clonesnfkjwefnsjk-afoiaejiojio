//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define NUM_DROPS 1000
#define POROSITY 0.5

int grid[HEIGHT][WIDTH];
int num_filled = 0;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void drop(int x, int y) {
    if (y >= HEIGHT) {
        return;
    }

    if (x >= WIDTH) {
        x = 0;
    }

    if (x < 0) {
        x = WIDTH - 1;
    }

    if (grid[y][x] == 0) {
        grid[y][x] = 1;
        num_filled++;
    }
}

void percolate(int x, int y) {
    if (y >= HEIGHT) {
        return;
    }

    if (x >= WIDTH) {
        x = 0;
    }

    if (x < 0) {
        x = WIDTH - 1;
    }

    if (grid[y][x] == 0) {
        grid[y][x] = 1;
        num_filled++;
    }
}

int main() {
    srand(time(0));

    init_grid();

    for (int i = 0; i < NUM_DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        drop(x, y);
    }

    printf("Percolation threshold: %d\n", (int) (HEIGHT * WIDTH * POROSITY));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}