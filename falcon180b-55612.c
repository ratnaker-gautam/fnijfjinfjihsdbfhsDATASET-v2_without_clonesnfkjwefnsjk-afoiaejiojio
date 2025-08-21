//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 //number of sites in the lattice
#define T 500 //number of time steps

int lattice[N][N]; //2D array to represent the lattice

void init() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            lattice[i][j] = 0; //initialize all sites to be empty
        }
    }
}

void print_lattice() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (lattice[i][j] == 1) {
                printf("*");
            } else {
                printf("-");
            }
        }
        printf("\n");
    }
}

int check_neighbors(int i, int j) {
    int count = 0;
    if (i > 0 && lattice[i-1][j] == 1) count++;
    if (i < N-1 && lattice[i+1][j] == 1) count++;
    if (j > 0 && lattice[i][j-1] == 1) count++;
    if (j < N-1 && lattice[i][j+1] == 1) count++;
    return count;
}

void percolate(int i, int j) {
    lattice[i][j] = 1; //set the site to be occupied
    printf("Site (%d,%d) is now occupied.\n",i,j);
}

int main() {
    srand(time(NULL));
    init();
    for (int t = 0; t < T; t++) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                int neighbors = check_neighbors(i,j);
                if (lattice[i][j] == 0 && neighbors == 3) {
                    percolate(i,j);
                }
            }
        }
        print_lattice();
    }
    return 0;
}