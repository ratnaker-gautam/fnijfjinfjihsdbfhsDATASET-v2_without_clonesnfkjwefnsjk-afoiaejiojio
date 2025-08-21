//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 3

int grid[ROWS][COLS] = {0};
int num_drops = 0;

void init_grid() {
    srand(time(NULL));

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = 1;
            }
        }
    }

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;

        if (grid[x][y] == 0) {
            grid[x][y] = 2;
            num_drops++;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else if (grid[i][j] == 2) {
                printf("D");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y;

    for (int i = 0; i < DROPS; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;

        if (grid[x][y] == 2) {
            int count = 0;

            if (x > 0 && grid[x - 1][y] == 1) {
                count++;
            }

            if (x < ROWS - 1 && grid[x + 1][y] == 1) {
                count++;
            }

            if (y > 0 && grid[x][y - 1] == 1) {
                count++;
            }

            if (y < COLS - 1 && grid[x][y + 1] == 1) {
                count++;
            }

            if (count >= THRESHOLD) {
                grid[x][y] = 1;
            }
        }
    }
}

int main() {
    init_grid();

    printf("Initial grid:\n");
    print_grid();

    percolate();

    printf("\nFinal grid:\n");
    print_grid();

    printf("Total drops: %d\n", num_drops);

    return 0;
}