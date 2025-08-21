//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int grid[ROWS][COLS];
int live_cells = 0;

void place_live_cells(int rows, int cols) {
    int x, y;

    srand(time(NULL));

    for (x = 0; x < rows; x++) {
        for (y = 0; y < cols; y++) {
            if (rand() % 10 < 5) {
                grid[x][y] = 1;
                live_cells++;
            }
        }
    }
}

void percolate(int row, int col, int rows, int cols) {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        return;
    }

    if (grid[row][col] == 0) {
        return;
    }

    grid[row][col] = 0;
    live_cells--;

    percolate(row + 1, col, rows, cols);
    percolate(row - 1, col, rows, cols);
    percolate(row, col + 1, rows, cols);
    percolate(row, col - 1, rows, cols);
}

void print_grid(int rows, int cols) {
    int x, y;

    for (x = 0; x < rows; x++) {
        for (y = 0; y < cols; y++) {
            printf("%d ", grid[x][y]);
        }
        printf("\n");
    }

    printf("Live cells: %d\n\n", live_cells);
}

int main() {
    int i;

    grid[0][0] = -1;
    grid[0][COLS - 1] = -1;
    grid[ROWS - 1][0] = -1;
    grid[ROWS - 1][COLS - 1] = -1;

    place_live_cells(ROWS, COLS);

    for (i = 0; i < 100; i++) {
        int x, y;

        for (x = 0; x < ROWS; x++) {
            for (y = 0; y < COLS; y++) {
                if (grid[x][y] == 1) {
                    percolate(x, y, ROWS, COLS);
                }
            }
        }

        print_grid(ROWS, COLS);
    }

    return 0;
}