//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 10
#define M 10

bool grid[N][M];
int open_sites;

void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

bool is_valid(int x, int y) {
    return x >= 0 && x < N && y >= 0 && y < M;
}

void connect(int x, int y) {
    if (!is_valid(x, y)) return;
    if (grid[x][y]) return;

    grid[x][y] = true;
    open_sites--;

    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (is_valid(i, j) && !grid[i][j]) {
                connect(i, j);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int num_trials = 10;

    for (int i = 0; i < num_trials; i++) {
        open_sites = N * M;
        for (int x = 0; x < N; x++) {
            for (int y = 0; y < M; y++) {
                if (rand() % 10 < 50) {
                    grid[x][y] = true;
                    open_sites--;
                }
            }
        }

        int x, y;
        while (open_sites > 0) {
            x = rand() % N;
            y = rand() % M;
            if (!grid[x][y]) {
                connect(x, y);
            }
        }

        printf("Percolation experiment %d:\n", i + 1);
        print_grid();
        printf("\n");
    }

    return 0;
}