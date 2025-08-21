//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int num_dropped = 0;

void init_grid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = -1;
        }
    }
}

void drop() {
    int x, y;
    do {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
    } while (grid[y][x]!= -1);

    grid[y][x] = 1;
    ++num_dropped;
}

void percolate() {
    int x, y;
    for (int k = 0; k < DROPS; ++k) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;

        if (grid[y][x] == 1) {
            int count = 0;

            if (y > 0 && grid[y - 1][x] == 1) {
                ++count;
            }

            if (y < HEIGHT - 1 && grid[y + 1][x] == 1) {
                ++count;
            }

            if (x > 0 && grid[y][x - 1] == 1) {
                ++count;
            }

            if (x < WIDTH - 1 && grid[y][x + 1] == 1) {
                ++count;
            }

            if (count >= THRESHOLD) {
                grid[y][x] = 0;
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_grid();

    for (int i = 0; i < DROPS; ++i) {
        drop();
    }

    percolate();

    print_grid();

    return 0;
}