//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POROSITY 0.5
#define DENSITY 0.8

enum {EMPTY = 0, WALL = 1, FULL = 2};

void init_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = WALL;
        }
    }
}

void randomize_grid(int grid[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = FULL;
            }
        }
    }
}

void print_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == WALL) {
                printf("X ");
            } else if (grid[i][j] == FULL) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void percolate_grid(int grid[ROWS][COLS]) {
    int num_full = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == FULL) {
                num_full++;
            }
        }
    }
    printf("Number of full cells: %d\n", num_full);
}

int main() {
    int grid[ROWS][COLS];
    init_grid(grid);
    randomize_grid(grid);
    print_grid(grid);
    percolate_grid(grid);
    return 0;
}