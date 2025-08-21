//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40

int grid[ROWS][COLS];

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void percolate() {
    int row = rand() % ROWS;
    int col = rand() % COLS;

    while (row < ROWS && grid[row][col] == 0) {
        grid[row][col] = 1;
        row++;
    }

    while (col < COLS && grid[row][col] == 0) {
        grid[row][col] = 1;
        col++;
    }
}

int main() {
    srand(time(NULL));

    init_grid();

    for (int i = 0; i < 1000; i++) {
        percolate();
        print_grid();
    }

    return 0;
}