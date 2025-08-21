//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 10

bool grid[N][N];
bool visited[N][N];
int open_sites;

void print_grid() {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            printf(grid[i][j] ? "##" : " . ");
        }
        printf("\n");
    }
}

bool is_valid_move(int row, int col) {
    return row >= 0 && row < N && col >= 0 && col < N && !visited[row][col];
}

void mark_cells(int row, int col) {
    visited[row][col] = true;
    open_sites--;

    for (int i = row - 1; i <= row + 1; ++i) {
        for (int j = col - 1; j <= col + 1; ++j) {
            if (is_valid_move(i, j) && grid[i][j]) {
                mark_cells(i, j);
            }
        }
    }
}

bool percolation_test() {
    bool result = false;
    for (int i = 0; i < N; ++i) {
        if (grid[0][i]) {
            open_sites = N * N;
            mark_cells(0, i);
            result = open_sites == 0;
            if (result) {
                break;
            }
        }
    }
    return result;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            grid[i][j] = rand() % 2;
            visited[i][j] = false;
            if (grid[i][j]) {
                open_sites++;
            }
        }
    }

    printf("Initial state:\n");
    print_grid();

    if (percolation_test()) {
        printf("Percolation detected!\n");
    } else {
        printf("No percolation detected.\n");
    }

    return 0;
}