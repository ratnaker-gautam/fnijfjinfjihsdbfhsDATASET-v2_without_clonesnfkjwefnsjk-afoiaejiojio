//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: systematic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int grid[10][10]; // 2D grid to represent the percolation system
int n; // number of nodes in the grid
int num_filled; // number of filled nodes
int top; // top of the filled nodes
int bottom; // bottom of the filled nodes

void init_grid() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            grid[i][j] = 0;
        }
    }
}

void fill_grid(int x, int y) {
    grid[x][y] = 1;
    num_filled++;
    if (y > top) {
        top = y;
    }
    if (y < bottom) {
        bottom = y;
    }
}

int is_filled(int x, int y) {
    if (x < 0 || y < 0 || x >= 10 || y >= 10) {
        return 0;
    }
    return grid[x][y];
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (is_filled(x-1, y)) {
        count++;
    }
    if (is_filled(x+1, y)) {
        count++;
    }
    if (is_filled(x, y-1)) {
        count++;
    }
    if (is_filled(x, y+1)) {
        count++;
    }
    return count;
}

int percolates() {
    for (int i = top; i <= bottom; i++) {
        for (int j = 0; j < 10; j++) {
            if (is_filled(j, i) && count_neighbors(j, i) == 2) {
                fill_grid(j, i);
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    n = rand() % 100 + 1;
    init_grid();
    for (int i = 0; i < n; i++) {
        int x = rand() % 10;
        int y = rand() % 10;
        fill_grid(x, y);
    }
    printf("Percolation threshold: %d\n", percolates());
    return 0;
}