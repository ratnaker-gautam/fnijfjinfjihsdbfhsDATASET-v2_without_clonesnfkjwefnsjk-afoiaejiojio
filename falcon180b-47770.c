//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10 // Grid size
#define P 0.5 // Probability of a site being open
#define T 0 // Top boundary
#define B 9 // Bottom boundary

int grid[N][N]; // Grid of sites
int n_open; // Number of open sites
int t_open; // Number of open sites on top boundary
int b_open; // Number of open sites on bottom boundary

void init() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }
}

void create_grid() {
    int i, j;
    for (i = 0; i < N; i++) {
        grid[i][0] = 1;
        grid[i][N-1] = 1;
    }
    for (j = 0; j < N; j++) {
        grid[0][j] = 1;
        grid[N-1][j] = 1;
    }
}

void display_grid() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int i, int j) {
    int count = 0;
    if (i > 0 && grid[i-1][j] == 1) {
        count++;
    }
    if (i < N-1 && grid[i+1][j] == 1) {
        count++;
    }
    if (j > 0 && grid[i][j-1] == 1) {
        count++;
    }
    if (j < N-1 && grid[i][j+1] == 1) {
        count++;
    }
    return count;
}

void percolate() {
    int i, j;
    for (i = 1; i < N-1; i++) {
        for (j = 1; j < N-1; j++) {
            int count = count_neighbors(i, j);
            if (grid[i][j] == 1 && count < 2) {
                grid[i][j] = 0;
                n_open--;
            } else if (grid[i][j] == 0 && count == 3) {
                grid[i][j] = 1;
                n_open++;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    create_grid();
    int k = 0;
    while (n_open > 0) {
        display_grid();
        percolate();
        k++;
    }
    printf("Percolation finished after %d steps.\n", k);
    return 0;
}