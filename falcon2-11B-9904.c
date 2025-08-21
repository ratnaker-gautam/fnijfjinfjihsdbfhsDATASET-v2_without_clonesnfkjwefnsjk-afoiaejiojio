//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 1000
#define COLS 1000
#define PERIMETER 4
#define EDGE_RATE 0.5
#define THRESHOLD 0.7

void percolate(int grid[ROWS][COLS], int rows, int cols) {
    srand(time(NULL));

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int neighbor_count = 0;

            if (i > 0 && j > 0) {
                if (grid[i-1][j-1] == 1) {
                    neighbor_count++;
                }
            }

            if (i > 0 && j < cols - 1) {
                if (grid[i-1][j+1] == 1) {
                    neighbor_count++;
                }
            }

            if (i < rows - 1 && j > 0) {
                if (grid[i+1][j-1] == 1) {
                    neighbor_count++;
                }
            }

            if (i < rows - 1 && j < cols - 1) {
                if (grid[i+1][j+1] == 1) {
                    neighbor_count++;
                }
            }

            if (grid[i][j] == 0 && neighbor_count >= (int)((double)EDGE_RATE * PERIMETER) && neighbor_count >= (int)((double)THRESHOLD * PERIMETER)) {
                grid[i][j] = 1;
                percolate(grid, rows, cols);
            }
        }
    }
}

int main() {
    int grid[ROWS][COLS] = {0};
    int rows = ROWS;
    int cols = COLS;

    percolate(grid, rows, cols);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}