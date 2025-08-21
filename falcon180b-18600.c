//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define DENSITY 0.5

int grid[ROWS][COLS];
int num_open = 0;

void init_grid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
            if (grid[i][j] == 1)
                num_open++;
        }
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1)
        count++;
    if (x < ROWS-1 && grid[x+1][y] == 1)
        count++;
    if (y > 0 && grid[x][y-1] == 1)
        count++;
    if (y < COLS-1 && grid[x][y+1] == 1)
        count++;
    return count;
}

void simulate() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j] == 1 && neighbors < 2) {
                grid[i][j] = 0;
                num_open--;
            } else if (grid[i][j] == 0 && neighbors == 3) {
                grid[i][j] = 1;
                num_open++;
            }
        }
    }
}

int main() {
    init_grid();
    int iters = 0;
    while (num_open > 0) {
        simulate();
        iters++;
        printf("Iteration %d: %d open sites\n", iters, num_open);
    }
    return 0;
}