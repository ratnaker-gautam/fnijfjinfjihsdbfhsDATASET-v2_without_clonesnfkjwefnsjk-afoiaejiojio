//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define THRESHOLD 0.5
#define NEIGHBORS 8

int grid[SIZE][SIZE];
int num_filled = 0;
int num_checked = 0;
int num_percolated = 0;

void initialize() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void check_percolation() {
    int top_row = 0;
    int bottom_row = SIZE - 1;
    while (top_row < bottom_row) {
        int row = rand() % (bottom_row - top_row + 1) + top_row;
        int col = rand() % SIZE;
        if (grid[row][col] == 1) {
            num_checked++;
            int num_neighbors = 0;
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (i == 0 && j == 0)
                        continue;
                    int r = row + i;
                    int c = col + j;
                    if (r >= 0 && r < SIZE && c >= 0 && c < SIZE && grid[r][c] == 1) {
                        num_neighbors++;
                    }
                }
            }
            if (num_neighbors >= NEIGHBORS) {
                grid[row][col] = 2;
                num_percolated++;
            }
        }
    }
}

int main() {
    initialize();
    int num_filled_cells = 0;
    while (num_filled_cells < SIZE * THRESHOLD) {
        int row = rand() % SIZE;
        int col = rand() % SIZE;
        if (grid[row][col] == 0) {
            grid[row][col] = 1;
            num_filled++;
            num_filled_cells++;
        }
    }
    check_percolation();
    printf("Number of filled cells: %d\n", num_filled);
    printf("Number of checked cells: %d\n", num_checked);
    printf("Number of percolated cells: %d\n", num_percolated);
    return 0;
}