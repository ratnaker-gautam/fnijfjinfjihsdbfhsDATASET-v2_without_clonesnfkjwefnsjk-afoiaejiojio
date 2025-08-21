//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define P 0.5

int grid[N][N];

void init() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }
}

void generate() {
    int i, j, k = 0;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[i][j] == 0 && rand() % 100 < P) {
                grid[i][j] = 1;
                k++;
            }
        }
    }
    printf("%.2f%% of the grid is open\n", 100 * (1 - k / (N * N)));
}

void display() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int i, j, k, l;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                k = i;
                l = j;
                while (k < N && grid[k][j] == 1) {
                    k++;
                }
                while (l < N && grid[i][l] == 1) {
                    l++;
                }
                for (int m = k; m <= l; m++) {
                    grid[i][m] = 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    generate();
    display();
    percolate();
    display();
    return 0;
}