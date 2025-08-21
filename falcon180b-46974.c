//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000
#define THRESHOLD 3

int grid[ROWS][COLS]; // The grid to simulate percolation on
int num_drops; // The number of drops that have fallen
int open_cells; // The number of open cells on the grid

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_drop(int x, int y) {
    grid[x][y] = 1;
    num_drops++;
}

void check_neighbors(int x, int y) {
    if (x > 0 && grid[x-1][y] == 1) {
        add_drop(x-1, y);
    }
    if (x < COLS-1 && grid[x+1][y] == 1) {
        add_drop(x+1, y);
    }
    if (y > 0 && grid[x][y-1] == 1) {
        add_drop(x, y-1);
    }
    if (y < ROWS-1 && grid[x][y+1] == 1) {
        add_drop(x, y+1);
    }
}

int count_open_cells() {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 0) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        add_drop(x, y);
    }
    int open_cells_count = count_open_cells();
    while (open_cells_count > THRESHOLD) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (grid[x][y] == 0) {
            add_drop(x, y);
        } else {
            check_neighbors(x, y);
        }
        open_cells_count = count_open_cells();
    }
    printf("Threshold reached at drop %d\n", num_drops);
    return 0;
}