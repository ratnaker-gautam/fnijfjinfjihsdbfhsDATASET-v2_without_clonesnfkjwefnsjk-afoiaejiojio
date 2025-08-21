//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RAND_MAX 32767
#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 3
#define BOTTOM (HEIGHT - 1)

int grid[HEIGHT][WIDTH];
int count = 0;
int threshold = THRESHOLD;
int bottom = BOTTOM;

void init() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_water(int x, int y) {
    if (y >= bottom) {
        grid[y][x] = 1;
    } else {
        grid[y][x] = 0;
    }
}

int check(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return 0;
    }
    if (y == bottom) {
        return 1;
    }
    if (grid[y][x] == 1) {
        return 1;
    }
    return 0;
}

void percolate(int x, int y) {
    if (y > bottom) {
        return;
    }
    if (check(x, y-1) && check(x+1, y) && check(x, y+1)) {
        add_water(x, y);
        count++;
    }
    if (check(x-1, y) && check(x, y+1)) {
        add_water(x-1, y+1);
        count++;
    }
    if (check(x+1, y) && check(x, y-1)) {
        add_water(x+1, y-1);
        count++;
    }
}

int main() {
    init();
    srand(time(NULL));
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = HEIGHT - 1;
        while (!check(x, y)) {
            y--;
        }
        percolate(x, y);
    }
    printf("Threshold: %d\n", threshold);
    printf("Drops: %d\n", DROPS);
    printf("Count: %d\n", count);
    return 0;
}