//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define M 100
#define P 0.5
#define T 100

int grid[N][N];
int n_droplets = 0;
int max_droplets = 0;

void init() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }
}

void percolate() {
    int i, j, k, l, m, n, count = 0;
    for (i = 1; i < N - 1; i++) {
        for (j = 1; j < N - 1; j++) {
            if (grid[i][j] == 1) {
                count = 0;
                if (grid[i - 1][j] == 1) {
                    count++;
                }
                if (grid[i + 1][j] == 1) {
                    count++;
                }
                if (grid[i][j - 1] == 1) {
                    count++;
                }
                if (grid[i][j + 1] == 1) {
                    count++;
                }
                if (count < 2) {
                    grid[i][j] = 0;
                    n_droplets--;
                }
            }
        }
    }
    for (i = 0; i < N; i++) {
        if (grid[i][0] == 1) {
            grid[i][0] = 0;
            n_droplets--;
        }
    }
    for (i = 0; i < N; i++) {
        if (grid[0][i] == 1) {
            grid[0][i] = 0;
            n_droplets--;
        }
    }
    for (i = 0; i < N; i++) {
        if (grid[N - 1][i] == 1) {
            grid[N - 1][i] = 0;
            n_droplets--;
        }
    }
    for (j = 0; j < N; j++) {
        if (grid[N - 1][j] == 1) {
            grid[N - 1][j] = 0;
            n_droplets--;
        }
    }
}

void add_droplet() {
    int i, j;
    while (1) {
        i = rand() % N;
        j = rand() % N;
        if (grid[i][j] == 0) {
            grid[i][j] = 1;
            n_droplets++;
            break;
        }
    }
    if (n_droplets > max_droplets) {
        max_droplets = n_droplets;
    }
}

int main() {
    int i, j, k;
    init();
    for (i = 0; i < T; i++) {
        for (j = 0; j < N; j++) {
            for (k = 0; k < N; k++) {
                if (grid[j][k] == 1) {
                    add_droplet();
                }
            }
        }
        percolate();
        printf("Droplets: %d  Max: %d\n", n_droplets, max_droplets);
    }
    return 0;
}