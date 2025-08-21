//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define N 32
#define M 32
#define ITERATIONS 100

static int grid[N][M];

static void init_grid(void)
{
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            grid[i][j] = rand() % 2;
        }
    }
}

static void print_grid(void)
{
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

static int count_neighbors(int i, int j)
{
    int count = 0;
    for (int ii = -1; ii <= 1; ++ii) {
        for (int jj = -1; jj <= 1; ++jj) {
            if (ii == 0 && jj == 0)
                continue;
            if ((i + ii >= 0) && (i + ii < N) && (j + jj >= 0) && (j + jj < M))
                count += grid[i + ii][j + jj];
        }
    }
    return count;
}

static void update_grid(void)
{
    int next_grid[N][M];
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            int count = count_neighbors(i, j);
            if (grid[i][j] == 1) {
                next_grid[i][j] = (count == 2 || count == 3);
            } else {
                next_grid[i][j] = (count == 3);
            }
        }
    }
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            grid[i][j] = next_grid[i][j];
        }
    }
}

int main(void)
{
    init_grid();
    print_grid();
    for (int i = 0; i < ITERATIONS; ++i) {
        update_grid();
        print_grid();
    }
    return 0;
}