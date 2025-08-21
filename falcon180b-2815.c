//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000

// Function prototypes
void init_grid(int grid[ROWS][COLS]);
void print_grid(int grid[ROWS][COLS]);
int check_neighbors(int grid[ROWS][COLS], int row, int col);
void percolate_drop(int grid[ROWS][COLS], int row, int col);

int main() {
    int grid[ROWS][COLS] = {0};
    int row = 0, col = 0;
    int drops = 0;

    init_grid(grid);

    while (drops < DROPS) {
        row = rand() % ROWS;
        col = rand() % COLS;

        if (grid[row][col] == 0) {
            grid[row][col] = 1;
            percolate_drop(grid, row, col);
            drops++;
        }
    }

    print_grid(grid);

    return 0;
}

void init_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int check_neighbors(int grid[ROWS][COLS], int row, int col) {
    int count = 0;

    if (row > 0 && grid[row - 1][col] == 1) count++;
    if (row < ROWS - 1 && grid[row + 1][col] == 1) count++;
    if (col > 0 && grid[row][col - 1] == 1) count++;
    if (col < COLS - 1 && grid[row][col + 1] == 1) count++;

    return count;
}

void percolate_drop(int grid[ROWS][COLS], int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) return;

    if (grid[row][col] == 0) {
        grid[row][col] = 1;
    }

    int neighbors = check_neighbors(grid, row, col);

    if (neighbors == 1) {
        grid[row][col] = 2;
    } else if (neighbors > 1) {
        grid[row][col] = 3;
    }
}