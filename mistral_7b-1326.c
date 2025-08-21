//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 10
#define M 10

bool grid[N][M];
int num_open_sites;

void print_grid() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void open_site(int i, int j) {
    if (i < 0 || i >= N || j < 0 || j >= M) return;
    if (grid[i][j]) return;

    grid[i][j] = true;
    num_open_sites++;

    if (i > 0 && grid[i - 1][j]) open_site(i - 1, j);
    if (i < N - 1 && grid[i + 1][j]) open_site(i + 1, j);
    if (j > 0 && grid[i][j - 1]) open_site(i, j - 1);
    if (j < M - 1 && grid[i][j + 1]) open_site(i, j + 1);
}

int main() {
    int i, j, x, y;
    bool percolated = false;

    srand(time(NULL));

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            grid[i][j] = rand() % 2;
            if (grid[i][j]) num_open_sites++;
        }
    }

    printf("Initial Configuration:\n");
    print_grid();

    while (!percolated && num_open_sites < (N * M)) {
        x = rand() % N;
        y = rand() % M;

        if (!grid[x][y]) {
            open_site(x, y);
            if (grid[0][y]) {
                percolated = true;
            }
        }
    }

    printf("\nFinal Configuration after %d iterations:\n", num_open_sites);
    print_grid();

    if (percolated) {
        printf("\nPercolation has occurred.\n");
    } else {
        printf("\nNo percolation has occurred.\n");
    }

    return 0;
}