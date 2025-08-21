//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define TOTAL_CELLS (ROWS * COLS)
#define DROP_RATE 0.5
#define INITIAL_DROPS 500

enum cell_state {
    EMPTY,
    OCCUPIED,
    DROPPING
};

struct cell {
    enum cell_state state;
    int drops;
};

void init_grid(struct cell grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j].state = EMPTY;
            grid[i][j].drops = 0;
        }
    }
}

void add_drop(struct cell *cell) {
    if (cell->state == EMPTY || cell->state == DROPPING) {
        cell->drops++;
        if (cell->drops >= DROP_RATE) {
            cell->state = OCCUPIED;
        }
    }
}

void simulate_percolation(struct cell grid[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < INITIAL_DROPS; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        grid[row][col].drops = DROP_RATE;
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            add_drop(&grid[i][j]);
        }
    }
}

void print_grid(struct cell grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j].state == EMPTY) {
                printf(".");
            } else if (grid[i][j].state == OCCUPIED) {
                printf("X");
            } else {
                printf("D");
            }
        }
        printf("\n");
    }
}

int main() {
    struct cell grid[ROWS][COLS];
    init_grid(grid);
    simulate_percolation(grid);
    print_grid(grid);
    return 0;
}