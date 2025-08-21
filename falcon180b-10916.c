//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define P 0.5
#define N_STEPS 100

int grid[ROWS][COLS];
int num_cells = 0;
int num_neighbors = 0;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
    num_cells = 0;
}

void add_cell(int x, int y) {
    grid[x][y] = 1;
    num_cells++;
}

void percolate() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                num_neighbors = 0;
                if (i > 0 && grid[i-1][j] == 1) {
                    num_neighbors++;
                }
                if (i < ROWS-1 && grid[i+1][j] == 1) {
                    num_neighbors++;
                }
                if (j > 0 && grid[i][j-1] == 1) {
                    num_neighbors++;
                }
                if (j < COLS-1 && grid[i][j+1] == 1) {
                    num_neighbors++;
                }
                if (num_neighbors == 0) {
                    grid[i][j] = 0;
                    num_cells--;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    int x, y;
    for (int i = 0; i < N_STEPS; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;
        if (grid[x][y] == 0) {
            add_cell(x, y);
        }
    }
    for (int i = 0; i < N_STEPS; i++) {
        percolate();
        printf("Step %d: %d cells\n", i+1, num_cells);
    }
    return 0;
}