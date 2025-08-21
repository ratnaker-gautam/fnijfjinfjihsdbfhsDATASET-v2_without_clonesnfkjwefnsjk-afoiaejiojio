//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROP_RATE 0.5
#define INITIAL_DENSITY 0.3

enum {
    EMPTY = 0,
    FULL = 1
};

void init_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

void add_drop(int grid[HEIGHT][WIDTH], int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        if (grid[y][x] == EMPTY) {
            grid[y][x] = FULL;
        }
    }
}

void percolate(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == FULL) {
                if (i > 0 && grid[i - 1][j] == EMPTY) {
                    grid[i - 1][j] = FULL;
                }
                if (j > 0 && grid[i][j - 1] == EMPTY) {
                    grid[i][j - 1] = FULL;
                }
            }
        }
    }
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == EMPTY) {
                printf(".");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int grid[HEIGHT][WIDTH];
    init_grid(grid);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 100 < DROP_RATE * INITIAL_DENSITY) {
                add_drop(grid, i, j);
            }
        }
    }
    printf("Initial grid:\n");
    print_grid(grid);
    percolate(grid);
    printf("\nFinal grid:\n");
    print_grid(grid);
    return 0;
}