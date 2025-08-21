//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DENSITY 0.5
#define NUM_DROPS 1000

int grid[ROWS][COLS];
int num_drops = 0;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if ((i!= 0 || j!= 0) && grid[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS]) {
                ++count;
            }
        }
    }
    return count;
}

void percolate(int x, int y) {
    grid[x][y] = 1;
    num_drops++;
    if (x > 0 && grid[x - 1][y] == 0) {
        percolate(x - 1, y);
    }
    if (x < ROWS - 1 && grid[x + 1][y] == 0) {
        percolate(x + 1, y);
    }
    if (y > 0 && grid[x][y - 1] == 0) {
        percolate(x, y - 1);
    }
    if (y < COLS - 1 && grid[x][y + 1] == 0) {
        percolate(x, y + 1);
    }
}

int main() {
    init_grid();
    print_grid();

    for (int i = 0; i < NUM_DROPS; ++i) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (grid[x][y] == 0 && count_neighbors(x, y) == 3) {
            percolate(x, y);
        }
    }

    print_grid();
    printf("Total drops: %d\n", num_drops);

    return 0;
}