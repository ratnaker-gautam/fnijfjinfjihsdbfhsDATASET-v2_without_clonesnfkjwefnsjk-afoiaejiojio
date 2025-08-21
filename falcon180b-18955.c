//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define MAX_DRIP_COUNT 100

void init_grid(char grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = '.';
        }
    }
}

void print_grid(char grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void add_drip(char grid[ROWS][COLS], int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        grid[row][col] = '*';
    }
}

void percolate(char grid[ROWS][COLS]) {
    int drips = 0;
    while (drips < MAX_DRIP_COUNT) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (grid[row][col] == '.') {
            add_drip(grid, row, col);
            drips++;
        }
    }
}

int main() {
    srand(time(NULL));
    char grid[ROWS][COLS];
    init_grid(grid);
    percolate(grid);
    print_grid(grid);
    return 0;
}