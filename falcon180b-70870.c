//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define DROPS 100

enum cell_status {
    EMPTY,
    FULL,
    BLOCKED
};

struct cell {
    enum cell_status status;
    int neighbors;
};

struct cell grid[ROWS][COLS];

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j].status = EMPTY;
            grid[i][j].neighbors = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j].status == EMPTY) {
                printf(".");
            } else if (grid[i][j].status == FULL) {
                printf("X");
            } else {
                printf("B");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS].status == FULL) {
                count++;
            }
        }
    }
    return count;
}

void percolate() {
    srand(time(NULL));
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (grid[x][y].status == EMPTY) {
            grid[x][y].status = FULL;
            grid[x][y].neighbors = count_neighbors(x, y);
        }
    }
}

int main() {
    init_grid();
    percolate();
    print_grid();
    return 0;
}