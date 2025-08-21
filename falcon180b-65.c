//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define THRESHOLD 0.5

int grid[ROWS][COLS];
int num_sites;
double threshold;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    num_sites = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                num_sites++;
            }
        }
    }
    threshold = (double) num_sites / (ROWS * COLS) * THRESHOLD;
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int top = 0;
    int bottom = ROWS - 1;
    int left = 0;
    int right = COLS - 1;

    while (top < bottom || left < right) {
        int x = rand() % (bottom - top + 1) + top;
        int y = rand() % (right - left + 1) + left;

        int count = 0;
        if (x > 0 && grid[x - 1][y] == 1) {
            count++;
        }
        if (x < bottom && grid[x + 1][y] == 1) {
            count++;
        }
        if (y > 0 && grid[x][y - 1] == 1) {
            count++;
        }
        if (y < right && grid[x][y + 1] == 1) {
            count++;
        }

        if (count >= threshold) {
            grid[x][y] = 1;
        } else {
            grid[x][y] = 0;
        }
    }
}

int main() {
    init_grid();
    print_grid();

    percolate();

    print_grid();

    return 0;
}