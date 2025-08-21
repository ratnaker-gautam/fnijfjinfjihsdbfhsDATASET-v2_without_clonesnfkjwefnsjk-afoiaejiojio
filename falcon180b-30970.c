//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DROPS 10000

#define INIT_ROWS 10
#define INIT_COLS 10
#define INIT_DROPS 100

int grid[MAX_ROWS][MAX_COLS];
int num_rows;
int num_cols;
int num_drops;
int top_row;
int bottom_row;
int left_col;
int right_col;
int total_drops;

void init_grid() {
    srand(time(NULL));
    num_rows = INIT_ROWS;
    num_cols = INIT_COLS;
    num_drops = INIT_DROPS;
    total_drops = 0;
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    top_row = 0;
    bottom_row = num_rows - 1;
    left_col = 0;
    right_col = num_cols - 1;
}

void percolate() {
    for (int i = 0; i < num_drops; i++) {
        int row = rand() % num_rows;
        int col = rand() % num_cols;
        if (row < top_row) {
            top_row = row;
        }
        if (row > bottom_row) {
            bottom_row = row;
        }
        if (col < left_col) {
            left_col = col;
        }
        if (col > right_col) {
            right_col = col;
        }
        if (grid[row][col] == 1) {
            grid[row][col] = 0;
        } else {
            grid[row][col] = 1;
        }
        total_drops++;
    }
}

void print_grid() {
    for (int i = top_row; i <= bottom_row; i++) {
        for (int j = left_col; j <= right_col; j++) {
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
    for (int i = 0; i < num_drops; i++) {
        percolate();
        print_grid();
    }
    printf("Total drops: %d\n", total_drops);
    return 0;
}