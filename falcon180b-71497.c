//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 20
#define NUM_CARS 50
#define RANDOM_SEED 42

void init_grid(int grid[NUM_ROWS][NUM_COLS]) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_car(int grid[NUM_ROWS][NUM_COLS], int row, int col) {
    grid[row][col] = 1;
}

void print_grid(int grid[NUM_ROWS][NUM_COLS]) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(RANDOM_SEED);
    int grid[NUM_ROWS][NUM_COLS];
    init_grid(grid);

    int num_cars_added = 0;
    while (num_cars_added < NUM_CARS) {
        int row = rand() % NUM_ROWS;
        int col = rand() % NUM_COLS;
        if (grid[row][col] == 0) {
            add_car(grid, row, col);
            num_cars_added++;
        }
    }

    printf("Traffic flow simulation:\n");
    print_grid(grid);

    return 0;
}