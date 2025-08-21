//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define DROPS 1000
#define THRESHOLD 3
#define EMPTY '.'
#define FULL '*'

int grid[HEIGHT][WIDTH];

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == FULL) count++;
    if (x < HEIGHT - 1 && grid[x + 1][y] == FULL) count++;
    if (y > 0 && grid[x][y - 1] == FULL) count++;
    if (y < WIDTH - 1 && grid[x][y + 1] == FULL) count++;
    return count;
}

void percolate_drop(int x, int y) {
    if (grid[x][y] == EMPTY) {
        grid[x][y] = FULL;
        if (count_neighbors(x, y) < THRESHOLD) {
            grid[x][y] = EMPTY;
        }
    }
}

int main() {
    init();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        percolate_drop(x, y);
    }
    print_grid();
    return 0;
}