//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_GRIDS 100
#define MAX_GRID_SIZE 100

// Function to create a random grid
void create_grid(int grid[MAX_GRID_SIZE][MAX_GRID_SIZE]) {
    for (int i = 0; i < MAX_GRID_SIZE; i++) {
        for (int j = 0; j < MAX_GRID_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Function to print the grid
void print_grid(int grid[MAX_GRID_SIZE][MAX_GRID_SIZE]) {
    for (int i = 0; i < MAX_GRID_SIZE; i++) {
        for (int j = 0; j < MAX_GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to simulate percolation
int percolation(int grid[MAX_GRID_SIZE][MAX_GRID_SIZE]) {
    int percolated = 0;
    for (int i = 0; i < MAX_GRID_SIZE; i++) {
        for (int j = 0; j < MAX_GRID_SIZE; j++) {
            if (grid[i][j] == 1) {
                if (i == 0) {
                    percolated = 1;
                } else if (grid[i - 1][j] == 1) {
                    grid[i][j] = 1;
                }
            }
        }
    }
    return percolated;
}

int main() {
    int grid[MAX_GRID_SIZE][MAX_GRID_SIZE];
    srand(time(NULL));
    create_grid(grid);
    print_grid(grid);
    printf("Percolated: %d\n", percolation(grid));
    return 0;
}