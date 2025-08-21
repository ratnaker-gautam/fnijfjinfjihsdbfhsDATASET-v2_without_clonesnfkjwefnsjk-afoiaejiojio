//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POROSITY 0.5
#define SQUARE_SIDE 10
#define TOTAL_DROPS 1000

typedef struct {
    int row;
    int col;
} Point;

void init_grid(char grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void draw_grid(char grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int is_valid_move(int row, int col, char grid[ROWS][COLS]) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return 0;
    }
    if (grid[row][col] == 1) {
        return 0;
    }
    return 1;
}

void percolate(char grid[ROWS][COLS], Point drop) {
    int row = drop.row;
    int col = drop.col;
    while (row < ROWS && is_valid_move(row, col, grid)) {
        grid[row][col] = 1;
        row++;
    }
}

int main() {
    srand(time(NULL));
    char grid[ROWS][COLS];
    init_grid(grid);

    for (int i = 0; i < TOTAL_DROPS; i++) {
        Point drop;
        drop.row = rand() % ROWS;
        drop.col = rand() % COLS;
        percolate(grid, drop);
    }

    draw_grid(grid);

    return 0;
}