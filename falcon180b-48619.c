//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define DROPS 100
#define THRESHOLD 3

int grid[ROWS][COLS];
int drops = 0;

void init_grid() {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            grid[i][j] = 0;
        }
    }
}

void draw_grid() {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if ((i!= 0 || j!= 0) && grid[row + i][col + j] == 1) {
                ++count;
            }
        }
    }
    return count;
}

void percolation() {
    srand(time(NULL));
    for (int i = 0; i < DROPS; ++i) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (grid[row][col] == 0) {
            grid[row][col] = 1;
            ++drops;
        }
    }
}

int main() {
    init_grid();
    percolation();
    draw_grid();
    printf("Dropped %d drops of water.\n", drops);
    return 0;
}