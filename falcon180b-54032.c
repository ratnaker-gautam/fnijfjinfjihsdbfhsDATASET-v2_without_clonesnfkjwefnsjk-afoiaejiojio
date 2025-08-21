//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_DROPS 100
#define DROP_RATE 0.5
#define DROP_VOLUME 0.1

enum Cell {
    EMPTY = 0,
    FULL = 1,
    DROPPED = 2
};

void init(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int neighbors = 0;

    if (x > 0 && grid[y][x - 1] == FULL) {
        neighbors++;
    }
    if (x < WIDTH - 1 && grid[y][x + 1] == FULL) {
        neighbors++;
    }
    if (y > 0 && grid[y - 1][x] == FULL) {
        neighbors++;
    }
    if (y < HEIGHT - 1 && grid[y + 1][x] == FULL) {
        neighbors++;
    }

    return neighbors;
}

void percolate(int grid[HEIGHT][WIDTH], int x, int y) {
    if (y == HEIGHT - 1) {
        grid[y][x] = DROPPED;
        return;
    }

    if (grid[y][x] == FULL) {
        grid[y][x] = DROPPED;
        percolate(grid, x, y + 1);
    } else if (grid[y][x] == EMPTY) {
        grid[y][x] = FULL;
        percolate(grid, x, y + 1);
    }
}

int main() {
    srand(time(NULL));

    int grid[HEIGHT][WIDTH];
    init(grid);

    for (int i = 0; i < NUM_DROPS; i++) {
        int x = rand() % WIDTH;
        int y = 0;

        while (y < HEIGHT && grid[y][x]!= EMPTY) {
            y++;
        }

        grid[y][x] = DROPPED;
        percolate(grid, x, y);
    }

    print_grid(grid);

    return 0;
}