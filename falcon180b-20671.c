//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Grid size
#define D 0.5 // Density of initial fluid
#define P 0.2 // Probability of fluid flow
#define T 100 // Number of iterations

int grid[N][N]; // Fluid grid
int count = 0; // Number of fluid sites

void init() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }
    for (i = 0; i < N; i++) {
        grid[i][0] = 1;
        grid[i][N-1] = 1;
    }
    for (j = 0; j < N; j++) {
        grid[0][j] = 1;
        grid[N-1][j] = 1;
    }
}

void display() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check(int x, int y) {
    if (x >= 0 && x < N && y >= 0 && y < N) {
        return 1;
    } else {
        return 0;
    }
}

void percolate() {
    int i, j, k, l;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                for (k = -1; k <= 1; k++) {
                    for (l = -1; l <= 1; l++) {
                        if (check(i+k, j+l) && grid[i+k][j+l] == 0) {
                            grid[i+k][j+l] = 1;
                            count++;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    int i, j;
    init();
    printf("Initial grid:\n");
    display();
    percolate();
    printf("\nFinal grid:\n");
    display();
    printf("\nNumber of fluid sites: %d\n", count);
    return 0;
}