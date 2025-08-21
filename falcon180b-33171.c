//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define NUM_CELLS (ROWS * COLS)
#define DROP_RATE 0.5
#define BOTTOM_ROW ROWS - 1

enum {
    EMPTY = 0,
    FULL = 1
};

int grid[ROWS][COLS];

void init_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = EMPTY;
        }
    }
    grid[0][0] = FULL;
}

void draw_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == FULL) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int row, int col) {
    int count = 0;
    if (row > 0 && grid[row - 1][col] == FULL) {
        count++;
    }
    if (col > 0 && grid[row][col - 1] == FULL) {
        count++;
    }
    if (row < ROWS - 1 && grid[row + 1][col] == FULL) {
        count++;
    }
    if (col < COLS - 1 && grid[row][col + 1] == FULL) {
        count++;
    }
    return count;
}

int main() {
    int i, j, k, neighbors;
    srand(time(NULL));

    init_grid();

    draw_grid();

    for (k = 0; k < 100; k++) {
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (grid[i][j] == EMPTY) {
                    if (count_neighbors(i, j) == 3) {
                        grid[i][j] = FULL;
                    }
                } else if (grid[i][j] == FULL) {
                    neighbors = count_neighbors(i, j);
                    if (neighbors < 2 || neighbors > 3) {
                        grid[i][j] = EMPTY;
                    }
                }
            }
        }
        draw_grid();
    }

    return 0;
}