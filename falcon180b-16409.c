//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROP_RATE 0.5
#define POROSITY_THRESHOLD 0.3

// Function to initialize the grid with random obstacles
void init_grid(int grid[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = 1;
            } else {
                grid[i][j] = 0;
            }
        }
    }
}

// Function to simulate percolation
void percolate(int grid[ROWS][COLS]) {
    int num_drops = 0;
    while (num_drops < 100) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            num_drops++;
        }
    }
}

// Function to check if the grid is percolated
int is_percolated(int grid[ROWS][COLS]) {
    int num_sites = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 0) {
                num_sites++;
            }
        }
    }
    return num_sites == 0;
}

// Function to print the grid
void print_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    int grid[ROWS][COLS];
    init_grid(grid);

    printf("Initial grid:\n");
    print_grid(grid);

    percolate(grid);

    printf("\nGrid after percolation:\n");
    print_grid(grid);

    if (is_percolated(grid)) {
        printf("\nThe grid is percolated.\n");
    } else {
        printf("\nThe grid is not percolated.\n");
    }

    return 0;
}