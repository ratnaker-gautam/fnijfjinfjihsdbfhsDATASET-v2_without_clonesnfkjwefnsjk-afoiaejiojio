//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define P 0.5

int main() {
    int grid[ROWS][COLS];
    int i, j;

    srand(time(NULL));

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }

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

    int num_cells = 0;

    while (num_cells < 1000) {
        int x = rand() % ROWS;
        int y = rand() % COLS;

        if (grid[x][y] == 1) {
            num_cells++;

            grid[x][y] = 2;

            if (x > 0 && grid[x - 1][y] == 1) {
                grid[x - 1][y] = 2;
            }

            if (x < ROWS - 1 && grid[x + 1][y] == 1) {
                grid[x + 1][y] = 2;
            }

            if (y > 0 && grid[x][y - 1] == 1) {
                grid[x][y - 1] = 2;
            }

            if (y < COLS - 1 && grid[x][y + 1] == 1) {
                grid[x][y + 1] = 2;
            }
        }
    }

    printf("\n\n");

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else if (grid[i][j] == 2) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}