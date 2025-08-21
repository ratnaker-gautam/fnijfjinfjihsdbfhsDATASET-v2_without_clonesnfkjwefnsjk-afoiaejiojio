//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POROSITY 0.5
#define DROPS 500

int random_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void init_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

int count_neighbors(int grid[ROWS][COLS], int i, int j) {
    int count = 0;
    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            if ((x!= 0 || y!= 0) && grid[i + x][j + y] == 1) {
                count++;
            }
        }
    }
    return count;
}

void percolate(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == 0 && neighbors >= 3) {
                grid[i][j] = 1;
            } else if (grid[i][j] == 1 && neighbors < 3) {
                grid[i][j] = 0;
            }
        }
    }
}

void print_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    int grid[ROWS][COLS];
    init_grid(grid);

    for (int i = 0; i < DROPS; i++) {
        int x = random_int(0, ROWS - 1);
        int y = random_int(0, COLS - 1);
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
        }
    }

    printf("Before percolation:\n");
    print_grid(grid);

    percolate(grid);

    printf("\nAfter percolation:\n");
    print_grid(grid);

    return 0;
}