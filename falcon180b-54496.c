//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROP 0.5
#define ROWS 20
#define COLS 30

int main() {
    int i, j, k, count = 0;
    int grid[ROWS][COLS] = {0};
    int neighbors = 0;
    int x, y;
    int top = 0;
    int bottom = ROWS - 1;

    srand(time(NULL));

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (i == 0 || i == ROWS - 1 || j == 0 || j == COLS - 1) {
                grid[i][j] = 1;
            }
        }
    }

    while (count < SIZE) {
        x = rand() % COLS;
        y = rand() % ROWS;

        if (grid[y][x] == 0 && y > 0 && y < ROWS - 1 && x > 0 && x < COLS - 1) {
            neighbors = 0;

            if (grid[y - 1][x] == 1) {
                neighbors++;
            }
            if (grid[y + 1][x] == 1) {
                neighbors++;
            }
            if (grid[y][x - 1] == 1) {
                neighbors++;
            }
            if (grid[y][x + 1] == 1) {
                neighbors++;
            }

            if (neighbors == 1) {
                grid[y][x] = 1;
                count++;
            }
        }
    }

    printf("Percolation completed with %d drops.\n", DROP * SIZE);

    return 0;
}