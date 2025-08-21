//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define THRESHOLD 0.5

typedef struct {
    int row;
    int col;
} Cell;

void init(Cell grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j].row = i;
            grid[i][j].col = j;
        }
    }
}

void print_grid(Cell grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("(%d,%d) ", grid[i][j].row, grid[i][j].col);
        }
        printf("\n");
    }
}

int count_neighbors(Cell grid[ROWS][COLS], int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int new_row = row + i;
            int new_col = col + j;
            if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS) {
                if (grid[new_row][new_col].row == row && grid[new_row][new_col].col == col)
                    count++;
            }
        }
    }
    return count;
}

void percolate(Cell grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j].row == -1 && grid[i][j].col == -1) {
                int neighbors = count_neighbors(grid, i, j);
                if (neighbors == 3) {
                    grid[i][j].row = 1;
                    grid[i][j].col = 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Cell grid[ROWS][COLS];
    init(grid);
    percolate(grid);
    print_grid(grid);
    return 0;
}