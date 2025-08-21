//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROP_RATE 0.5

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

int count_neighbors(int grid[ROWS][COLS], int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(row + i + ROWS) % ROWS][(col + j + COLS) % COLS] == 1) {
                count++;
            }
        }
    }
    return count;
}

void percolate(int grid[ROWS][COLS]) {
    srand(time(NULL));
    int row = rand() % ROWS;
    int col = rand() % COLS;
    while (grid[row][col] == 0) {
        row = rand() % ROWS;
        col = rand() % COLS;
    }
    grid[row][col] = 1;
}

int main() {
    int grid[ROWS][COLS];
    init_grid(grid);

    int num_filled = 0;
    while (num_filled < 100) {
        percolate(grid);
        num_filled = 0;
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (grid[i][j] == 1) {
                    num_filled++;
                }
            }
        }
        printf("%.2f%% filled\n", (double)num_filled / (ROWS * COLS) * 100);
        print_grid(grid);
        printf("\n");
    }

    return 0;
}