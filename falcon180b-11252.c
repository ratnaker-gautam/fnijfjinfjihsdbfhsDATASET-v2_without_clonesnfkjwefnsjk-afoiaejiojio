//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 0.5

int grid[HEIGHT][WIDTH];
int count = 0;

void init() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = 0;
        }
    }
}

void percolate() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i - 1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i - 1][j] = 0;
                    ++count;
                } else if (i < HEIGHT - 1 && grid[i + 1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i + 1][j] = 0;
                    ++count;
                } else if (j > 0 && grid[i][j - 1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j - 1] = 0;
                    ++count;
                } else if (j < WIDTH - 1 && grid[i][j + 1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j + 1] = 0;
                    ++count;
                }
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    init();

    for (int i = 0; i < DROPS; ++i) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (y == 0 || y == HEIGHT - 1) {
            grid[y][x] = 1;
        } else if (x == 0 || x == WIDTH - 1) {
            grid[y][x] = 1;
        } else if (grid[y - 1][x] == 1 || grid[y + 1][x] == 1 || grid[y][x - 1] == 1 || grid[y][x + 1] == 1) {
            grid[y][x] = 1;
        }
    }

    percolate();

    print_grid();

    printf("Total drops: %d\n", DROPS);
    printf("Total percolations: %d\n", count);

    return 0;
}