//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 10
#define M 10

bool grid[N][M];
int open_sites;

void print_grid() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void open_site(int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= M || grid[x][y]) {
        return;
    }

    grid[x][y] = true;
    open_sites++;

    if (x > 0 && grid[x - 1][y]) {
        open_site(x - 1, y);
    }
    if (x < N - 1 && grid[x + 1][y]) {
        open_site(x + 1, y);
    }
    if (y > 0 && grid[x][y - 1]) {
        open_site(x, y - 1);
    }
    if (y < M - 1 && grid[x][y + 1]) {
        open_site(x, y + 1);
    }
}

bool percolates() {
    for (int i = 0; i < N; i++) {
        if (i == 0 && grid[i][0]) {
            return true;
        }
        if (grid[i][0]) {
            return true;
        }
    }

    return false;
}

int main() {
    int x, y;
    srand(time(NULL));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            grid[i][j] = rand() % 2;
            if (grid[i][j]) {
                open_sites++;
            }
        }
    }

    printf("Initial state:\n");
    print_grid();

    open_site(rand() % N, rand() % M);

    while (open_sites < N * M && !percolates()) {
        open_site(rand() % N, rand() % M);
    }

    if (percolates()) {
        printf("Percolation occurs.\n");
    } else {
        printf("Percolation does not occur.\n");
    }

    printf("Final state:\n");
    print_grid();

    return 0;
}