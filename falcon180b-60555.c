//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500
#define THRESHOLD 0.5

int grid[ROWS][COLS];
int num_drops;
float porosity;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = (rand() % 2)? 1 : 0;
        }
    }
}

void percolate() {
    int row, col;
    for (int i = 0; i < DROPS; i++) {
        row = rand() % ROWS;
        col = rand() % COLS;
        if (grid[row][col] == 1) {
            grid[row][col] = 0;
            num_drops++;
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

int main() {
    init_grid();
    percolate();
    float total_cells = ROWS * COLS;
    porosity = (float) num_drops / total_cells;
    printf("Porosity: %.2f\n", porosity);
    print_grid();
    return 0;
}