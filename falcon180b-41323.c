//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 100
#define THRESHOLD 3

int grid[ROWS][COLS];
int drops;

void init_grid() {
    int i, j;
    srand(time(NULL));
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void draw_grid() {
    int i, j;
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            if(grid[i][j]) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate_row(int row) {
    int col, count;
    if(row >= ROWS) {
        return;
    }
    count = 0;
    for(col=0; col<COLS; col++) {
        if(grid[row][col]) {
            grid[row][col] = 0;
            count++;
        }
    }
    if(count == THRESHOLD) {
        grid[row][count-1] = 1;
    }
}

void percolate_col(int col) {
    int row, count;
    if(col >= COLS) {
        return;
    }
    count = 0;
    for(row=0; row<ROWS; row++) {
        if(grid[row][col]) {
            grid[row][col] = 0;
            count++;
        }
    }
    if(count == THRESHOLD) {
        grid[count-1][col] = 1;
    }
}

int main() {
    int i, j;
    init_grid();
    draw_grid();
    for(i=0; i<DROPS; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if(row == 0 || row == ROWS-1) {
            percolate_row(row);
        } else if(col == 0 || col == COLS-1) {
            percolate_col(col);
        } else {
            percolate_row(row);
            percolate_col(col);
        }
        draw_grid();
        printf("\n");
    }
    return 0;
}