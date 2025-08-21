//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

int grid[ROWS][COLS];
int num_drops = 0;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void drop(int x, int y) {
    if (y >= COLS) {
        printf("Drop fell off the bottom at (%d,%d)\n", x, y);
        return;
    }

    if (grid[y][x] == 1) {
        grid[y][x] = 2;
        printf("Drop landed on solid block at (%d,%d)\n", x, y);
    } else {
        grid[y][x] = 1;
        printf("Drop landed on empty block at (%d,%d)\n", x, y);
    }
}

int count_neighbors(int x, int y) {
    int count = 0;

    if (x > 0 && grid[y][x-1] == 1) count++;
    if (x < COLS-1 && grid[y][x+1] == 1) count++;
    if (y > 0 && grid[y-1][x] == 1) count++;
    if (y < ROWS-1 && grid[y+1][x] == 1) count++;

    return count;
}

void percolate(int x, int y) {
    if (y >= COLS) return;

    int neighbors = count_neighbors(x, y);

    if (neighbors == 0 && grid[y][x] == 1) {
        grid[y][x] = 0;
        num_drops++;
    } else if (neighbors == 1 && grid[y][x] == 2) {
        grid[y][x] = 1;
    }
}

int main() {
    srand(time(NULL));

    init_grid();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % COLS;
        int y = rand() % ROWS;

        if (y == 0) {
            drop(x, y);
            continue;
        }

        drop(x, y);
    }

    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            percolate(x, y);
        }
    }

    printf("Total drops: %d\n", num_drops);

    return 0;
}