//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define POROSITY 0.5
#define NUM_DROPS 1000

// Function prototypes
void init(int grid[ROWS][COLS]);
int is_valid(int x, int y);
int count_neighbors(int grid[ROWS][COLS], int x, int y);
void percolate(int grid[ROWS][COLS], int x, int y);
void print_grid(int grid[ROWS][COLS]);

int main() {
    srand(time(NULL));

    int grid[ROWS][COLS];
    init(grid);

    for (int i = 0; i < NUM_DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;

        if (is_valid(x, y)) {
            grid[x][y] = 1;
            percolate(grid, x, y);
        }
    }

    print_grid(grid);

    return 0;
}

void init(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

int is_valid(int x, int y) {
    return x >= 0 && x < ROWS && y >= 0 && y < COLS;
}

int count_neighbors(int grid[ROWS][COLS], int x, int y) {
    int count = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (is_valid(x + i, y + j)) {
                count += grid[x + i][y + j];
            }
        }
    }

    return count;
}

void percolate(int grid[ROWS][COLS], int x, int y) {
    if (count_neighbors(grid, x, y) >= 3) {
        grid[x][y] = 1;
    }
}

void print_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d", grid[i][j]);
        }
        printf("\n");
    }
}