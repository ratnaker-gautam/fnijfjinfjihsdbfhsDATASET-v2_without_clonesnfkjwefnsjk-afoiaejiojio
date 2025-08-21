//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POROSITY 0.2
#define NUM_CELLS (ROWS * COLS)

void init_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = -1;
        }
    }
}

void create_border(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        grid[i][0] = 0;
        grid[i][COLS - 1] = 0;
    }

    for (int j = 0; j < COLS; j++) {
        grid[0][j] = 0;
        grid[ROWS - 1][j] = 0;
    }
}

void percolate(int grid[ROWS][COLS]) {
    int num_cells = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == -1) {
                grid[i][j] = num_cells;
                num_cells++;
            }
        }
    }

    int top_row = 0;
    int bot_row = ROWS - 1;

    while (bot_row >= top_row) {
        for (int i = top_row; i <= bot_row; i++) {
            for (int j = 0; j < COLS; j++) {
                if (grid[i][j] == -1) {
                    grid[i][j] = num_cells;
                    num_cells++;
                }
            }
        }

        top_row++;
        bot_row--;
    }
}

void print_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == -1) {
                printf(" ");
            } else {
                printf("%d ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int grid[ROWS][COLS];
    init_grid(grid);
    create_border(grid);
    percolate(grid);

    printf("Initial Grid:\n");
    print_grid(grid);

    return 0;
}