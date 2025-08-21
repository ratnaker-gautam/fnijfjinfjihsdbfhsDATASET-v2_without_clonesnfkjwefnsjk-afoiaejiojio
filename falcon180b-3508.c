//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

int grid[ROWS][COLS];

void init_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int i, j, k, count = 0;
    for (i = 1; i < ROWS - 1; i++) {
        for (j = 1; j < COLS - 1; j++) {
            if (grid[i][j] == 1) {
                count = 0;
                if (grid[i - 1][j] == 1) {
                    count++;
                }
                if (grid[i + 1][j] == 1) {
                    count++;
                }
                if (grid[i][j - 1] == 1) {
                    count++;
                }
                if (grid[i][j + 1] == 1) {
                    count++;
                }
                if (count > 0) {
                    grid[i][j] = 0;
                }
            }
        }
    }
}

void drop() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 0 && rand() % 2 == 0) {
                grid[i][j] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    int drops = 0;
    while (drops < DROPS) {
        print_grid();
        drop();
        percolate();
        drops++;
    }
    return 0;
}