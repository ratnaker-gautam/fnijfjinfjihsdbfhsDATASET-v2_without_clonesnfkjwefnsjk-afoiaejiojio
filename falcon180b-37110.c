//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define THRESHOLD 0.5

int grid[ROWS][COLS];
int num_cells = 0;
double threshold = THRESHOLD;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
            if (grid[i][j] == 1) {
                num_cells++;
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[row + i][col + j] == 1) {
                count++;
            }
        }
    }
    return count;
}

void percolate() {
    int row, col;
    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            if (grid[row][col] == 1) {
                int neighbors = count_neighbors(row, col);
                if (neighbors == 0) {
                    grid[row][col] = 0;
                    num_cells--;
                } else if (neighbors > threshold * (ROWS - 1) * (COLS - 1)) {
                    grid[row][col] = 0;
                    num_cells--;
                }
            }
        }
    }
}

int main() {
    init_grid();
    printf("Initial grid:\n");
    print_grid();
    int iter = 0;
    while (num_cells > 0) {
        percolate();
        iter++;
        printf("Iteration %d:\n", iter);
        print_grid();
    }
    return 0;
}