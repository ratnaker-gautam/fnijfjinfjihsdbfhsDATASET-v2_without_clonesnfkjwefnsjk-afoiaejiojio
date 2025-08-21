//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define DROPS 500

int grid[ROWS][COLS];
int drops = 0;
int top = 0;
int bottom = ROWS - 1;

void init_grid() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void draw_grid() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j]) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void drop() {
    int i, j;

    i = rand() % ROWS;
    j = rand() % COLS;

    if (grid[i][j] == 0) {
        grid[i][j] = 1;
        drops++;
    } else {
        grid[i][j] = 0;
    }
}

void percolate() {
    int i, j, k;

    for (k = 0; k < 4; k++) {
        i = rand() % ROWS;
        j = rand() % COLS;

        if (grid[i][j] == 1) {
            if (i > 0 && grid[i - 1][j] == 0) {
                grid[i - 1][j] = 1;
            } else if (i < ROWS - 1 && grid[i + 1][j] == 0) {
                grid[i + 1][j] = 1;
            } else if (j > 0 && grid[i][j - 1] == 0) {
                grid[i][j - 1] = 1;
            } else if (j < COLS - 1 && grid[i][j + 1] == 0) {
                grid[i][j + 1] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    init_grid();

    while (drops < DROPS) {
        drop();
        percolate();
        drops++;
    }

    draw_grid();

    return 0;
}