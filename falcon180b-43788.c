//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define N_DROPS 1000
#define DROP_PROB 0.5

int grid[SIZE][SIZE];
int drops = 0;

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void connect_cells(int i, int j) {
    if (i > 0 && grid[i-1][j] == 1) {
        grid[i][j] = 1;
    }
    if (i < SIZE-1 && grid[i+1][j] == 1) {
        grid[i][j] = 1;
    }
    if (j > 0 && grid[i][j-1] == 1) {
        grid[i][j] = 1;
    }
    if (j < SIZE-1 && grid[i][j+1] == 1) {
        grid[i][j] = 1;
    }
}

int check_drop(int i, int j) {
    if (i == 0 || i == SIZE-1 || j == 0 || j == SIZE-1) {
        return 0;
    }
    if (grid[i-1][j] == 1 && grid[i][j] == 0 && grid[i+1][j] == 1) {
        connect_cells(i, j);
        return 1;
    }
    if (grid[i][j-1] == 1 && grid[i][j] == 0 && grid[i][j+1] == 1) {
        connect_cells(i, j);
        return 1;
    }
    return 0;
}

void percolate() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0 && rand() % 100 < DROP_PROB * 100) {
                drops++;
                connect_cells(i, j);
            }
        }
    }
}

int main() {
    srand(time(0));
    init_grid();
    for (int i = 0; i < N_DROPS; i++) {
        percolate();
    }
    printf("Total drops: %d\n", drops);
    return 0;
}