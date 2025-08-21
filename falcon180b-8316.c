//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Size of the grid
#define P 0.5 // Probability of a site being open
#define D 0.1 // Drip rate
#define T 1000 // Number of drops

int grid[N][N]; // The grid
int n_open_sites; // Number of open sites
double prob; // Probability of a site being open
int i, j, k; // Loop variables
int x, y; // Coordinates of a site
double r; // Random number

void init_grid() {
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = 0; // Closed site
        }
    }
}

void add_site(int x, int y) {
    i = rand() % N;
    j = rand() % N;
    if (grid[i][j] == 0) {
        grid[i][j] = 1;
        n_open_sites++;
    }
    else {
        add_site(x, y);
    }
}

void percolate() {
    int x, y;
    for (k = 0; k < T; k++) {
        i = rand() % N;
        j = rand() % N;
        if (grid[i][j] == 1) {
            x = i;
            y = j;
            while (grid[x][y] == 1) {
                x++;
                y++;
            }
            if (x < N && grid[x][y] == 0) {
                grid[x][y] = 1;
                n_open_sites++;
            }
        }
    }
}

void main() {
    srand(time(NULL));
    init_grid();
    for (i = 0; i < N*N; i++) {
        add_site(rand() % N, rand() % N);
    }
    printf("Number of open sites: %d\n", n_open_sites);
    percolate();
    printf("Number of open sites after percolation: %d\n", n_open_sites);
    return 0;
}