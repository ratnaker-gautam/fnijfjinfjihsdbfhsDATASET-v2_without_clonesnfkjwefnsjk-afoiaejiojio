//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROW 20
#define MAX_COL 30
#define DROP_PROBABILITY 0.5
#define NUM_DROPS 1000

int grid[MAX_ROW][MAX_COL];
int num_drops = 0;

void init_grid() {
    int i, j;
    for (i = 0; i < MAX_ROW; i++) {
        for (j = 0; j < MAX_COL; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_water(int row, int col) {
    if (row >= 0 && row < MAX_ROW && col >= 0 && col < MAX_COL) {
        grid[row][col] = 1;
        num_drops++;
    }
}

int count_neighbors(int row, int col) {
    int count = 0;
    if (row > 0 && grid[row-1][col] == 1) count++;
    if (col > 0 && grid[row][col-1] == 1) count++;
    if (row < MAX_ROW-1 && grid[row+1][col] == 1) count++;
    if (col < MAX_COL-1 && grid[row][col+1] == 1) count++;
    return count;
}

void percolate(int row, int col) {
    if (row >= 0 && row < MAX_ROW && col >= 0 && col < MAX_COL) {
        int count = count_neighbors(row, col);
        if (count == 3) {
            add_water(row, col);
        } else if (count == 2 && rand() % 2 == 0) {
            add_water(row, col);
        }
    }
}

int main() {
    int i, j;
    srand(time(NULL));
    init_grid();
    for (i = 0; i < NUM_DROPS; i++) {
        int row = rand() % MAX_ROW;
        int col = rand() % MAX_COL;
        percolate(row, col);
    }
    printf("Total drops: %d\n", num_drops);
    for (i = 0; i < MAX_ROW; i++) {
        for (j = 0; j < MAX_COL; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    return 0;
}