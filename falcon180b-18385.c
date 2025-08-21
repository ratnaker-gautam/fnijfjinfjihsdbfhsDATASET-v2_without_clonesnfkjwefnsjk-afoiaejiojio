//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Number of sites
#define P 0.5 // Probability of site being occupied
#define MAX 1000 // Maximum number of iterations

int site[N][N]; // Site array
int n_sites; // Number of sites occupied

void init() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            site[i][j] = 0;
        }
    }
    n_sites = 0;
}

int count_neighbors(int i, int j) {
    int count = 0;
    if (i > 0 && site[i-1][j] == 1) count++;
    if (i < N-1 && site[i+1][j] == 1) count++;
    if (j > 0 && site[i][j-1] == 1) count++;
    if (j < N-1 && site[i][j+1] == 1) count++;
    return count;
}

void percolate() {
    int i, j, k, count;
    for (k = 0; k < N*N; k++) {
        i = rand() % N;
        j = rand() % N;
        if (site[i][j] == 0) {
            site[i][j] = 1;
            n_sites++;
        }
    }
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (site[i][j] == 0) {
                count = count_neighbors(i, j);
                if (count == 1) {
                    site[i][j] = 1;
                    n_sites++;
                }
            }
        }
    }
}

int main() {
    int i, j;
    srand(time(NULL));
    init();
    percolate();
    printf("Number of sites occupied: %d\n", n_sites);
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (site[i][j] == 1) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
    return 0;
}