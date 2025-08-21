//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int grid[ROWS][COLS];

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    init_grid();

    // Open up some random sites
    for (int i = 0; i < ROWS * COLS / 2; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        grid[row][col] = 1;
    }

    // Check for percolation
    int percolates = 0;
    for (int i = 0; i < ROWS; i++) {
        if (grid[i][0] == 1) {
            percolates = 1;
            break;
        }
    }

    if (percolates) {
        printf("The grid percolates!\n");
    } else {
        printf("The grid does not percolate.\n");
    }

    print_grid();

    return 0;
}