//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10 // Size of the grid
#define DROPS 100 // Number of water drops

int grid[SIZE][SIZE]; // The grid to hold the water
int num_filled; // Number of filled cells

// Function prototypes
void init_grid();
void percolate();
void print_grid();
int count_filled();

int main() {
    init_grid();
    percolate();
    print_grid();
    printf("Number of filled cells: %d\n", count_filled());
    return 0;
}

// Initialize the grid with empty cells
void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

// Percolate water through the grid
void percolate() {
    int i, j;
    for (int k = 0; k < DROPS; k++) {
        i = rand() % SIZE;
        j = rand() % SIZE;
        if (grid[i][j] == 0) {
            grid[i][j] = 1;
            num_filled++;
        }
    }
}

// Print the grid
void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

// Count the number of filled cells
int count_filled() {
    int count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    return count;
}