//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define COLS 20
#define ROWS 10

int grid[ROWS][COLS];
int num_filled = 0;
int top_row = -1;
int bottom_row = -1;
int left_col = -1;
int right_col = -1;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_water() {
    int r = rand() % ROWS;
    int c = rand() % COLS;
    if (grid[r][c] == 0) {
        grid[r][c] = 1;
        num_filled++;
        if (top_row == -1 || r < top_row) {
            top_row = r;
        }
        if (bottom_row == -1 || r > bottom_row) {
            bottom_row = r;
        }
        if (left_col == -1 || c < left_col) {
            left_col = c;
        }
        if (right_col == -1 || c > right_col) {
            right_col = c;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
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
    srand(time(NULL));
    init_grid();
    int num_drops = 0;
    while (num_filled < COLS * ROWS / 2) {
        add_water();
        num_drops++;
        print_grid();
        printf("Drops: %d\n", num_drops);
        printf("Filled: %d\n", num_filled);
        printf("Top row: %d\n", top_row);
        printf("Bottom row: %d\n", bottom_row);
        printf("Left column: %d\n", left_col);
        printf("Right column: %d\n", right_col);
        printf("\n");
        fflush(stdout);
    }
    return 0;
}