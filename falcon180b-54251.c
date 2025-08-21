//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000
#define THRESHOLD 3

int grid[ROWS][COLS];
int num_drops;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_drop(int x, int y) {
    grid[y][x] = 1;
    num_drops++;
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[y][x-1]) count++;
    if (x < COLS-1 && grid[y][x+1]) count++;
    if (y > 0 && grid[y-1][x]) count++;
    if (y < ROWS-1 && grid[y+1][x]) count++;
    return count;
}

void percolate(int x, int y) {
    if (x < 0 || x >= COLS || y < 0 || y >= ROWS) return;
    if (grid[y][x] == 1) {
        if (count_neighbors(x, y) >= THRESHOLD) {
            add_drop(x, y);
        }
    } else if (grid[y][x] == 0 && count_neighbors(x, y) == THRESHOLD) {
        add_drop(x, y);
    }
}

void simulate() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % COLS;
        int y = rand() % ROWS;
        add_drop(x, y);
    }
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % COLS;
        int y = rand() % ROWS;
        percolate(x, y);
    }
    printf("Total drops: %d\n", num_drops);
}

int main() {
    simulate();
    return 0;
}