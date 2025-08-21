//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Size of the grid
#define M 100 // Number of iterations
#define P 0.5 // Probability of a site being open
#define T 0.1 // Threshold for a site to be considered open

int grid[N][N]; // Grid of sites
int num_open_sites; // Number of open sites

void initialize_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }
}

void create_border() {
    for (int i = 0; i < N; i++) {
        grid[i][0] = 1;
        grid[i][N-1] = 1;
    }
    for (int j = 0; j < N; j++) {
        grid[0][j] = 1;
        grid[N-1][j] = 1;
    }
}

void percolate() {
    int k = 0;
    while (k < M) {
        int i = rand() % N;
        int j = rand() % N;
        if (grid[i][j] == 0 && rand() % 100 < P) {
            grid[i][j] = 1;
            num_open_sites++;
        }
        k++;
    }
}

void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    initialize_grid();
    create_border();

    for (int i = 0; i < M; i++) {
        percolate();
        printf("Iteration %d:\n", i+1);
        print_grid();
        printf("Number of open sites: %d\n", num_open_sites);
        printf("\n");
    }

    return 0;
}