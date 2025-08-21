//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int top, bottom;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
    top = HEIGHT - 1;
    bottom = 0;
}

void percolate() {
    for (int i = top; i >= bottom; i--) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                if (i > top) {
                    grid[i][j] = 0;
                    grid[i - 1][j] = 1;
                    top--;
                } else if (i < bottom) {
                    grid[i][j] = 0;
                    grid[i + 1][j] = 1;
                    bottom++;
                }
            }
        }
    }
}

void print_grid() {
    for (int i = top; i <= bottom; i++) {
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

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (y < top || y >= bottom) {
            continue;
        }

        grid[y][x] = 1;
        percolate();
    }

    print_grid();

    return 0;
}