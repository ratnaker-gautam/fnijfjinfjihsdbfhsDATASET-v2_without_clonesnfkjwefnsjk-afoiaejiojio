//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int count = 0;

void init() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_water() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    if (grid[y][x] == 0 && y > 0 && grid[y-1][x] == 1) {
        grid[y][x] = 1;
        count++;
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init();

    for (int i = 0; i < DROPS; i++) {
        add_water();
        print_grid();
    }

    printf("\nTotal drops: %d\n", count);

    return 0;
}