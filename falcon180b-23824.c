//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000

int grid[ROWS][COLS];
int num_drops;

void init_grid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void draw_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int i, j, k, count = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    if (count == 0) {
        printf("All drops have percolated through the coffee.\n");
        exit(0);
    }
}

void drop() {
    int i, j;
    i = rand() % ROWS;
    j = rand() % COLS;
    if (i == 0 && grid[i][j] == 1) {
        grid[i][j] = 0;
    } else if (i == ROWS - 1 && grid[i][j] == 1) {
        grid[i][j] = 0;
    } else if (j == 0 && grid[i][j] == 1) {
        grid[i][j] = 0;
    } else if (j == COLS - 1 && grid[i][j] == 1) {
        grid[i][j] = 0;
    } else if (grid[i][j] == 0) {
        grid[i][j] = 1;
    } else {
        grid[i][j] = 0;
    }
}

int main() {
    init_grid();
    draw_grid();
    int i;
    for (i = 0; i < DROPS; i++) {
        drop();
        draw_grid();
        percolate();
    }
    return 0;
}