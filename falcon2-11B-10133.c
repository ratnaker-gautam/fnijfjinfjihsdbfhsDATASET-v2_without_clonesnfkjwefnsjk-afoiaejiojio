//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define ROWS 100
#define COLS 100
#define SCALE 10

void display(int *grid) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i * COLS + j]) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    int grid[ROWS][COLS];
    int i, j, n;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }

    for (n = 0; n < 100; n++) {
        int neighbor_count = 0;
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (grid[i][j]) {
                    neighbor_count += (grid[(i - 1) % ROWS][(j - 1) % COLS]) + (grid[(i + 1) % ROWS][(j - 1) % COLS]) + (grid[(i - 1) % ROWS][(j + 1) % COLS]) + (grid[(i + 1) % ROWS][(j + 1) % COLS]);
                }
            }
        }

        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (grid[i][j] == 1) {
                    if (neighbor_count == 2 || neighbor_count == 3) {
                        grid[i][j] = 1;
                    } else {
                        grid[i][j] = 0;
                    }
                } else if (grid[i][j] == 0) {
                    if (neighbor_count == 3) {
                        grid[i][j] = 1;
                    }
                }
            }
        }
    }

    display(grid);

    return 0;
}