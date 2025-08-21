//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // number of sites
#define M 6 // number of neighbors
#define P 0.5 // probability of a site being occupied
#define D 0.1 // probability of a site being destroyed
#define T 100 // number of iterations

// Function to initialize the lattice with random values
void initialize(int lattice[][M]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            lattice[i][j] = rand() % 2; // 0 or 1
        }
    }
}

// Function to update the lattice with new values
void update(int lattice[][M], int x, int y) {
    int i, j, count = 0;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            count += lattice[(x + i + N) % N][(y + j + M) % M];
        }
    }
    if (lattice[x][y] == 1 && count < M - 1)
        lattice[x][y] = 0;
    else if (lattice[x][y] == 0 && count >= M - 1)
        lattice[x][y] = 1;
}

// Function to simulate percolation
void simulation(int lattice[][M]) {
    int i, j, x, y, t;
    for (t = 0; t < T; t++) {
        for (i = 0; i < N; i++) {
            for (j = 0; j < M; j++) {
                if (lattice[i][j] == 1) {
                    x = rand() % N;
                    y = rand() % M;
                    update(lattice, x, y);
                }
            }
        }
    }
}

int main() {
    int lattice[N][M];
    srand(time(NULL));
    initialize(lattice);
    simulation(lattice);
    return 0;
}