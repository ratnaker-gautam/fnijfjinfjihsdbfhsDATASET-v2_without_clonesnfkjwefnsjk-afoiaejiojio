//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 5000

int grid[HEIGHT][WIDTH];
int drops = 0;

void init() {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            grid[i][j] = 0;
        }
    }
}

void percolate() {
    int i, j, k, count = 0;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            if (grid[i][j] == 1) {
                count = 0;
                for (k = -1; k <= 1; ++k) {
                    if (i + k >= 0 && i + k < HEIGHT && grid[i + k][j] == 1) {
                        ++count;
                    }
                }
                for (k = -1; k <= 1; ++k) {
                    if (j + k >= 0 && j + k < WIDTH && grid[i][j + k] == 1) {
                        ++count;
                    }
                }
                if (count == 1) {
                    grid[i][j] = 0;
                }
            }
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init();
    int i;
    for (i = 0; i < DROPS; ++i) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (y == 0 || y == HEIGHT - 1) {
            continue;
        }
        if (grid[y][x] == 0) {
            grid[y][x] = 1;
            ++drops;
        }
    }
    printf("Drops: %d\n", drops);
    percolate();
    printf("Percolation:\n");
    print_grid();
    return 0;
}