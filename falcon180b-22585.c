//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100 // size of grid
#define DROP 0.5 // probability of water dropping through a cell

int grid[SIZE][SIZE]; // the grid
int num_drops; // number of drops
int num_filled; // number of filled cells

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void simulate_percolation() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        grid[i][0] = 1;
        grid[i][SIZE - 1] = 1;
    }
    for (int j = 0; j < SIZE; j++) {
        grid[0][j] = 1;
        grid[SIZE - 1][j] = 1;
    }
    for (int k = 0; k < SIZE * SIZE; k++) {
        int i = rand() % SIZE;
        int j = rand() % SIZE;
        if (grid[i][j] == 0 && rand() % 100 < DROP) {
            grid[i][j] = 1;
            num_drops++;
            num_filled++;
        }
    }
}

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    init_grid();
    simulate_percolation();
    print_grid();
    printf("Number of drops: %d\n", num_drops);
    printf("Number of filled cells: %d\n", num_filled);
    return 0;
}