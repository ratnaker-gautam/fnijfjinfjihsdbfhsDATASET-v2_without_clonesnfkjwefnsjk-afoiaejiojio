//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define ROWS 9
#define COLS 9
#define BOX_SIZE 3

typedef struct {
    int val;
    bool is_set;
} Cell;

Cell grid[ROWS][COLS];

void print_grid() {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (grid[i][j].is_set) {
                printf("%d ", grid[i][j].val);
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

bool is_valid(int row, int col, int num) {
    for (int i = 0; i < ROWS; ++i) {
        if (grid[i][col].val == num) {
            return false;
        }
    }

    for (int j = 0; j < COLS; ++j) {
        if (grid[row][j].val == num) {
            return false;
        }
    }

    int box_row = row - row % BOX_SIZE;
    int box_col = col - col % BOX_SIZE;

    for (int i = box_row; i < box_row + BOX_SIZE; ++i) {
        for (int j = box_col; j < box_col + BOX_SIZE; ++j) {
            if (grid[i][j].val == num) {
                return false;
            }
        }
    }

    return true;
}

void solve() {
    srand(time(NULL));

    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (!grid[i][j].is_set) {
                int num = rand() % 9 + 1;

                if (is_valid(i, j, num)) {
                    grid[i][j].val = num;
                    grid[i][j].is_set = true;
                }
            }
        }
    }

    print_grid();
}

int main() {
    solve();

    return 0;
}