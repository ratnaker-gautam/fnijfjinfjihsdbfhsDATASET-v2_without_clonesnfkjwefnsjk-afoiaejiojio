//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Function prototypes
void initialize_grid(int grid[MAX_SIZE][MAX_SIZE]);
void display_grid(int grid[MAX_SIZE][MAX_SIZE]);
void percolation_step(int grid[MAX_SIZE][MAX_SIZE]);
void percolation_loop(int grid[MAX_SIZE][MAX_SIZE]);

// Function definitions
void initialize_grid(int grid[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void display_grid(int grid[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void percolation_step(int grid[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (grid[i][j] == 0) {
                grid[i][j] = 1;
                if (i == 0) {
                    grid[i][j] = 2;
                } else if (i == MAX_SIZE - 1) {
                    grid[i][j] = 2;
                } else {
                    if (grid[i + 1][j] == 2 && grid[i - 1][j] == 2) {
                        grid[i][j] = 2;
                    }
                }
            }
        }
    }
}

void percolation_loop(int grid[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (grid[i][j] == 0) {
                percolation_step(grid);
                display_grid(grid);
            }
        }
    }
}

int main() {
    int grid[MAX_SIZE][MAX_SIZE];
    initialize_grid(grid);
    display_grid(grid);
    percolation_loop(grid);
    return 0;
}