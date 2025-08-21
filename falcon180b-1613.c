//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define DROPS 500

int grid[ROWS][COLS];
int num_filled;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    num_filled = 0;
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int check_neighbors(int row, int col) {
    int count = 0;
    if (row > 0 && grid[row - 1][col] == 1) {
        count++;
    }
    if (row < ROWS - 1 && grid[row + 1][col] == 1) {
        count++;
    }
    if (col > 0 && grid[row][col - 1] == 1) {
        count++;
    }
    if (col < COLS - 1 && grid[row][col + 1] == 1) {
        count++;
    }
    return count;
}

void percolate() {
    int row, col;
    for (int i = 0; i < DROPS; i++) {
        row = rand() % ROWS;
        col = rand() % COLS;
        if (grid[row][col] == 0) {
            grid[row][col] = 1;
            num_filled++;
        }
    }
}

int main() {
    init_grid();
    printf("Initial grid:\n");
    print_grid();

    percolate();
    printf("\nAfter percolation:\n");
    print_grid();

    return 0;
}