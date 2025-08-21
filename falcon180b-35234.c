//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000
#define THRESHOLD 3

int grid[ROWS][COLS];
int num_drops = 0;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) {
        count++;
    }
    if (x < ROWS - 1 && grid[x + 1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y - 1] == 1) {
        count++;
    }
    if (y < COLS - 1 && grid[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void percolate(int x, int y) {
    grid[x][y] = 1;
    num_drops++;
}

int main() {
    init_grid();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;

        if (grid[x][y] == 0 && count_neighbors(x, y) == THRESHOLD) {
            percolate(x, y);
        }
    }

    printf("Number of drops: %d\n", num_drops);

    return 0;
}