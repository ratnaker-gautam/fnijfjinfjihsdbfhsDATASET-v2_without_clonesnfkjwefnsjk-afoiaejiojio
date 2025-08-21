//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

int grid[ROWS][COLS];

void init_grid() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 0) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int i, j, count = 0;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int live_neighbors = 0;

            if (i > 0 && grid[i - 1][j] == 1) {
                live_neighbors++;
            }
            if (j > 0 && grid[i][j - 1] == 1) {
                live_neighbors++;
            }
            if (i < ROWS - 1 && grid[i + 1][j] == 1) {
                live_neighbors++;
            }
            if (j < COLS - 1 && grid[i][j + 1] == 1) {
                live_neighbors++;
            }

            if (live_neighbors == 3 || live_neighbors == 4) {
                grid[i][j] = 1;
            } else if (live_neighbors!= 2) {
                grid[i][j] = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();

    int iterations = 0;

    while (1) {
        print_grid();
        next_generation();
        iterations++;

        if (iterations == 100) {
            break;
        }

        usleep(100000);
    }

    return 0;
}