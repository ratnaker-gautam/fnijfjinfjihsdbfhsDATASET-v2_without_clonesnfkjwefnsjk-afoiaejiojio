//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

int grid[SIZE][SIZE];
int num_sites = 0;

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = -1;
        }
    }
}

int is_valid_site(int i, int j) {
    if (i < 0 || i >= SIZE || j < 0 || j >= SIZE) {
        return 0;
    }
    return 1;
}

int is_connected(int i, int j) {
    if (grid[i][j] == 1) {
        return 1;
    }
    if (grid[i][j] == -1) {
        return 0;
    }
    grid[i][j] = -1;
    int neighbors = 0;
    if (is_valid_site(i - 1, j) && grid[i - 1][j] == 1) {
        neighbors++;
    }
    if (is_valid_site(i + 1, j) && grid[i + 1][j] == 1) {
        neighbors++;
    }
    if (is_valid_site(i, j - 1) && grid[i][j - 1] == 1) {
        neighbors++;
    }
    if (is_valid_site(i, j + 1) && grid[i][j + 1] == 1) {
        neighbors++;
    }
    if (neighbors > 0) {
        return 1;
    }
    return 0;
}

void percolate() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == -1) {
                if (is_connected(i, j)) {
                    grid[i][j] = 1;
                    num_sites++;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    int k = 0;
    while (k < SIZE * SIZE) {
        int i = rand() % SIZE;
        int j = rand() % SIZE;
        if (grid[i][j] == -1) {
            grid[i][j] = 1;
            num_sites++;
            k++;
        }
    }
    printf("Number of sites: %d\n", num_sites);
    percolate();
    printf("Percolation threshold: %f\n", (double)num_sites / (SIZE * SIZE));
    return 0;
}