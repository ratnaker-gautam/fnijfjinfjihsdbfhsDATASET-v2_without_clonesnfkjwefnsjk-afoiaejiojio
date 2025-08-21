//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 500
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];

void init() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void percolate() {
    int i, j, k, count = 0;
    for (i = 1; i < HEIGHT - 1; i++) {
        for (j = 1; j < WIDTH - 1; j++) {
            count = 0;
            if (grid[i][j] == 1) {
                if (grid[i - 1][j] == 1) count++;
                if (grid[i + 1][j] == 1) count++;
                if (grid[i][j - 1] == 1) count++;
                if (grid[i][j + 1] == 1) count++;
                if (count < THRESHOLD) {
                    grid[i][j] = 0;
                }
            }
        }
    }
}

void drop() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < DROPS; i++) {
        j = rand() % HEIGHT;
        while (j == 0 || j == HEIGHT - 1) {
            j = rand() % HEIGHT;
        }
        grid[j][rand() % WIDTH] = 1;
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    drop();
    percolate();
    print_grid();
    return 0;
}