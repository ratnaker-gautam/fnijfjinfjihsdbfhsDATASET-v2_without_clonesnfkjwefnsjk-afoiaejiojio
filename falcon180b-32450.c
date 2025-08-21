//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 50

int grid[SIZE][SIZE];
int num_cells = 0;
int top_row = 0;
int bottom_row = SIZE - 1;
int left_column = 0;
int right_column = SIZE - 1;

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_cell(int row, int col) {
    grid[row][col] = 1;
    num_cells++;
    if (row < top_row) {
        top_row = row;
    }
    if (row > bottom_row) {
        bottom_row = row;
    }
    if (col < left_column) {
        left_column = col;
    }
    if (col > right_column) {
        right_column = col;
    }
}

void percolate() {
    for (int i = top_row; i <= bottom_row; i++) {
        for (int j = left_column; j <= right_column; j++) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i - 1][j] == 0) {
                    add_cell(i - 1, j);
                }
                if (i < SIZE - 1 && grid[i + 1][j] == 0) {
                    add_cell(i + 1, j);
                }
                if (j > 0 && grid[i][j - 1] == 0) {
                    add_cell(i, j - 1);
                }
                if (j < SIZE - 1 && grid[i][j + 1] == 0) {
                    add_cell(i, j + 1);
                }
            }
        }
    }
}

int main() {
    srand(time(0));
    init_grid();
    int num_cells_to_add = SIZE * SIZE / 4;
    for (int i = 0; i < num_cells_to_add; i++) {
        int row = rand() % SIZE;
        int col = rand() % SIZE;
        add_cell(row, col);
    }
    percolate();
    for (int i = top_row; i <= bottom_row; i++) {
        for (int j = left_column; j <= right_column; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
    return 0;
}