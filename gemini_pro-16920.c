//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 5
#define P 0.5

int grid[N][N];
int visited[N][N];

void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    // Initialize the grid
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() < P * RAND_MAX;
        }
    }

    // Initialize the visited array
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            visited[i][j] = 0;
        }
    }

    // Perform percolation
    int percolates = 0;
    for (int i = 0; i < N; i++) {
        if (grid[i][0] == 1) {
            percolates = dfs(i, 0);
            break;
        }
    }

    // Print the grid
    print_grid();

    // Print the result
    if (percolates) {
        printf("The grid percolates.\n");
    } else {
        printf("The grid does not percolate.\n");
    }

    return 0;
}

int dfs(int i, int j) {
    if (i < 0 || i >= N || j < 0 || j >= N) {
        return 0;
    }

    if (visited[i][j] == 1) {
        return 0;
    }

    visited[i][j] = 1;

    if (grid[i][j] == 0) {
        return 0;
    }

    if (i == N - 1) {
        return 1;
    }

    return dfs(i + 1, j) || dfs(i - 1, j) || dfs(i, j + 1) || dfs(i, j - 1);
}