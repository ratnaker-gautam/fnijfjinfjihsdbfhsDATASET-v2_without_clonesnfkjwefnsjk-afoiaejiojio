//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 20

int grid[SIZE][SIZE];
int num_filled = 0;

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void percolate() {
    int x, y;
    int filled = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                if (i == 0 && grid[i + 1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i + 1][j] = 0;
                    num_filled--;
                } else if (i == SIZE - 1 && grid[i - 1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i - 1][j] = 0;
                    num_filled--;
                } else if (j == 0 && grid[i][j + 1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j + 1] = 0;
                    num_filled--;
                } else if (j == SIZE - 1 && grid[i][j - 1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j - 1] = 0;
                    num_filled--;
                } else if (grid[i - 1][j] == 1 && grid[i + 1][j] == 1 && grid[i][j - 1] == 1 && grid[i][j + 1] == 1) {
                    grid[i][j] = 0;
                    num_filled--;
                }
            }
        }
    }
}

void fill_grid() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = 1;
                num_filled++;
            }
        }
    }
}

int main() {
    init_grid();
    fill_grid();
    int k = 0;
    while (num_filled > 0) {
        percolate();
        k++;
    }
    printf("It took %d percolations to empty the grid.\n", k);
    return 0;
}