//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define P_DENSITY 0.5

int grid[ROWS][COLS];
int num_filled;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
            if (grid[i][j] == 1) {
                num_filled++;
            }
        }
    }
    printf("Initial grid:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int top, bottom, left, right;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                top = i - 1;
                bottom = i + 1;
                left = j - 1;
                right = j + 1;
                if (top >= 0 && grid[top][j] == 0) {
                    grid[top][j] = 1;
                    num_filled++;
                }
                if (bottom < ROWS && grid[bottom][j] == 0) {
                    grid[bottom][j] = 1;
                    num_filled++;
                }
                if (left >= 0 && grid[i][left] == 0) {
                    grid[i][left] = 1;
                    num_filled++;
                }
                if (right < COLS && grid[i][right] == 0) {
                    grid[i][right] = 1;
                    num_filled++;
                }
            }
        }
    }
}

void print_grid() {
    printf("Grid after percolation:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
    printf("Number of filled cells: %d\n", num_filled);
}

int main() {
    init_grid();
    percolate();
    print_grid();
    return 0;
}