//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 10

typedef struct {
    bool grid[N][N];
    int water_level;
} PercolationSimulator;

void print_grid(PercolationSimulator* psim) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf(("%s") , (psim->grid[i][j] ? " █" : " □"));
        }
        printf("\n");
    }
    printf("Water Level: %d\n", psim->water_level);
}

void fill_randomly(PercolationSimulator* psim) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            psim->grid[i][j] = rand() % 2;
            if (psim->grid[i][j]) psim->water_level++;
        }
    }
}

bool is_percolated(PercolationSimulator* psim) {
    bool result = false;
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (psim->grid[i][j]) {
                simulate_drain(psim, i, j, &result);
                if (result) break;
            }
        }
        if (result) break;
    }

    return result;
}

void simulate_drain(PercolationSimulator* psim, int i, int j, bool* result) {
    int dx[4] = {-1, 0, 1, 1};
    int dy[4] = {-1, 1, 1, 0};
    int x, y;
    bool drained = false;

    psim->grid[i][j] = false;
    psim->water_level--;

    for (int k = 0; k < 4 && !drained; k++) {
        x = i + dx[k];
        y = j + dy[k];

        if (x >= 0 && x < N && y >= 0 && y < N) {
            if (psim->grid[x][y]) {
                simulate_drain(psim, x, y, &drained);
            }
        }
    }

    *result = drained;
}

int main() {
    PercolationSimulator psim;
    bool percolated;

    printf("Initial state:\n");
    fill_randomly(&psim);
    print_grid(&psim);

    percolated = is_percolated(&psim);

    if (percolated) {
        printf("Percolation detected!\n");
    } else {
        printf("No percolation detected.\n");
    }

    return 0;
}