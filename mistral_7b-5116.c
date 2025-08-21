//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: ultraprecise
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
            printf(grid[i][j] ? " %c" : " * ");
        }
        printf("\n");
    }
}

bool is_valid(int x, int y) {
    return x >= 0 && x < N && y >= 0 && y < M;
}

bool site_is_open(int x, int y) {
    return grid[x][y];
}

void open_site(int x, int y) {
    if (is_valid(x, y) && !site_is_open(x, y)) {
        num_open_sites++;
        grid[x][y] = true;

        if (x > 0 && site_is_open(x - 1, y)) open_site(x - 1, y);
        if (x < N - 1 && site_is_open(x + 1, y)) open_site(x + 1, y);
        if (y > 0 && site_is_open(x, y - 1)) open_site(x, y - 1);
        if (y < M - 1 && site_is_open(x, y + 1)) open_site(x, y + 1);
    }
}

int main() {
    int i, j, x, y;

    srand(time(NULL));

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            grid[i][j] = rand() % 2;
            num_open_sites += grid[i][j];
        }
    }

    printf("Initial state:\n");
    print_grid();

    int clicks = 0;
    while (num_open_sites < N * M) {
        printf("Click (%d, %d): ", x = rand() % N, y = rand() % M);
        scanf("%d%d", &i, &j);

        if (is_valid(i, j) && !site_is_open(i, j)) {
            open_site(i, j);
            clicks++;
        }

        printf("State after click (%d, %d):\n", i, j);
        print_grid();
        printf("Number of open sites: %d\n", num_open_sites);
    }

    printf("Percolation achieved in %d clicks.\n", clicks);

    return 0;
}