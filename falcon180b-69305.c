//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000

int grid[ROWS][COLS];
int num_dropped = 0;
int num_connected = 0;
int top_row = 0;
int bottom_row = ROWS - 1;
int left_col = 0;
int right_col = COLS - 1;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void draw_grid() {
    for (int i = top_row; i <= bottom_row; i++) {
        for (int j = left_col; j <= right_col; j++) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int check_row(int row) {
    int count = 0;
    for (int i = 0; i <= right_col; i++) {
        if (grid[row][i] == 1) {
            count++;
        }
    }
    return count;
}

int check_col(int col) {
    int count = 0;
    for (int i = top_row; i <= bottom_row; i++) {
        if (grid[i][col] == 1) {
            count++;
        }
    }
    return count;
}

void drop_water() {
    int row = rand() % ROWS;
    int col = rand() % COLS;
    if (row >= top_row && row <= bottom_row && col >= left_col && col <= right_col) {
        if (grid[row][col] == 0) {
            grid[row][col] = 1;
            num_dropped++;
            if (check_row(row) == 1 && check_col(col) == 1) {
                num_connected++;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        drop_water();
    }
    draw_grid();
    printf("Dropped: %d\n", num_dropped);
    printf("Connected: %d\n", num_connected);
    return 0;
}