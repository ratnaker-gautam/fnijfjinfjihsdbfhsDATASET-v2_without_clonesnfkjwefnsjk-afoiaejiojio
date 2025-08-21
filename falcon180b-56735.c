//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 3

int grid[ROWS][COLS];

void init_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) {
        count++;
    }
    if (x < COLS-1 && grid[x+1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y-1] == 1) {
        count++;
    }
    if (y < ROWS-1 && grid[x][y+1] == 1) {
        count++;
    }
    return count;
}

void percolate(int x, int y) {
    if (x < 0 || x >= COLS || y < 0 || y >= ROWS) {
        return;
    }
    if (grid[y][x] == 1) {
        grid[y][x] = 2; // mark as percolated
    }
}

void simulate() {
    int i, j, k, neighbors;
    srand(time(NULL));
    init_grid();
    for (k = 0; k < DROPS; k++) {
        i = rand() % ROWS;
        j = rand() % COLS;
        if (grid[i][j] == 0) {
            grid[i][j] = 1; // drop water
            neighbors = count_neighbors(i, j);
            if (neighbors >= THRESHOLD) {
                percolate(i, j);
            }
        }
    }
    print_grid();
}

int main() {
    simulate();
    return 0;
}