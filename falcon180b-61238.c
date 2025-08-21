//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int count = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void percolate() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i - 1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i - 1][j] = 0;
                    count++;
                } else if (i < HEIGHT - 1 && grid[i + 1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i + 1][j] = 0;
                    count++;
                } else if (j > 0 && grid[i][j - 1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j - 1] = 0;
                    count++;
                } else if (j < WIDTH - 1 && grid[i][j + 1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j + 1] = 0;
                    count++;
                }
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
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
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        grid[y][x] = 1;
    }
    print_grid();
    for (int i = 0; i < DROPS; i++) {
        percolate();
        print_grid();
    }
    printf("Total number of drops: %d\n", count);
    return 0;
}