//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define N 100
#define P 0.5

bool grid[N][N];

void init_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = false;
        }
    }
}

void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", grid[i][j] ? '*' : ' ');
        }
        printf("\n");
    }
}

void percolate() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j]) {
                if (i == 0) {
                    grid[i][j] = true;
                } else if (i == N - 1) {
                    grid[i][j] = true;
                } else if (grid[i + 1][j] || grid[i - 1][j]) {
                    grid[i][j] = true;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (rand() / (double)RAND_MAX < P) {
                grid[i][j] = true;
            }
        }
    }
    print_grid();
    percolate();
    print_grid();
    return 0;
}