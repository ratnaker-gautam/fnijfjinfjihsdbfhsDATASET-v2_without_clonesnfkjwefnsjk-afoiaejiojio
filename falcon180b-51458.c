//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10 // size of the grid
#define D 0.5 // probability of a site being open

int grid[N][N]; // the grid of sites
int num_open_sites; // number of open sites
int num_closed_sites; // number of closed sites
int num_percolated_sites; // number of percolated sites

void initialize_grid() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = (rand() % 2)? 0 : 1; // randomly assign open or closed
        }
    }
    num_open_sites = num_closed_sites = num_percolated_sites = 0;
}

void print_grid() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void percolate(int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= N) {
        return; // out of bounds
    }
    if (grid[x][y] == 0) {
        num_percolated_sites++;
        grid[x][y] = 2; // mark as percolated
    } else if (grid[x][y] == 1) {
        num_open_sites--;
        num_closed_sites++;
        grid[x][y] = 0; // mark as closed
    }
}

void check_percolation() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                percolate(i, j);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_grid();
    print_grid();
    check_percolation();
    printf("Number of open sites: %d\n", num_open_sites);
    printf("Number of closed sites: %d\n", num_closed_sites);
    printf("Number of percolated sites: %d\n", num_percolated_sites);
    return 0;
}