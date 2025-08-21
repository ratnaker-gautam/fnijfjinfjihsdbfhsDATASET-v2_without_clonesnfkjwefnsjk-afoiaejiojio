//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

int main() {
    int grid[ROWS][COLS];
    int drops = 0;
    int top = 0;
    int bottom = ROWS - 1;
    int left = 0;
    int right = COLS - 1;
    int neighbors = 0;
    int x, y;
    int dx[4] = { 0, 1, 0, -1 };
    int dy[4] = { 1, 0, -1, 0 };
    srand(time(NULL));

    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            grid[x][y] = rand() % 2;
        }
    }

    while (drops < DROPS) {
        x = rand() % ROWS;
        y = rand() % COLS;

        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            drops++;
        }
    }

    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            if (grid[x][y] == 1) {
                neighbors = 0;

                if (x > 0 && grid[x - 1][y] == 1) {
                    neighbors++;
                }

                if (x < ROWS - 1 && grid[x + 1][y] == 1) {
                    neighbors++;
                }

                if (y > 0 && grid[x][y - 1] == 1) {
                    neighbors++;
                }

                if (y < COLS - 1 && grid[x][y + 1] == 1) {
                    neighbors++;
                }

                if (neighbors!= 1) {
                    grid[x][y] = 0;
                }
            }
        }
    }

    for (x = 0; x < ROWS; x++) {
        for (y = 0; y < COLS; y++) {
            if (grid[x][y] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}