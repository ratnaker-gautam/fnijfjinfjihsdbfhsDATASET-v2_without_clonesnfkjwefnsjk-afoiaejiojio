//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POROSITY 0.3
#define DRAIN 0.0
#define SOURCE 1.0

int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void init_grid(int grid[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = rand_int(0, 1);
        }
    }
}

void print_grid(int grid[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int grid[ROWS][COLS], int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) {
        count++;
    }
    if (x < COLS - 1 && grid[x + 1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y - 1] == 1) {
        count++;
    }
    if (y < ROWS - 1 && grid[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void percolate(int grid[ROWS][COLS], int x, int y) {
    if (grid[x][y] == 1) {
        grid[x][y] = 2;
    }
}

int main() {
    srand(time(NULL));
    int grid[ROWS][COLS];
    init_grid(grid);
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 0 && rand_int(0, 1) < POROSITY) {
                percolate(grid, i, j);
            }
        }
    }
    print_grid(grid);
    return 0;
}