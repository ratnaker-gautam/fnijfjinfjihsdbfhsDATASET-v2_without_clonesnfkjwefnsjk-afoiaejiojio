//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

#define N 10
#define M 10

typedef struct {
    uint8_t grid[N][M];
    uint8_t visited[N][M];
    int total_open;
} Percolation;

void print_grid(Percolation* p) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }
}

bool is_valid(int row, int col, Percolation* p) {
    return row >= 0 && row < N && col >= 0 && col < M && p->visited[row][col] == 0;
}

bool open_site(int row, int col, Percolation* p) {
    if (!is_valid(row, col, p)) {
        return false;
    }

    p->grid[row][col] = 1;
    p->visited[row][col] = 1;
    ++p->total_open;

    int neighbors = 0;
    if (row > 0 && is_valid(row - 1, col, p) && p->grid[row - 1][col] == 0) {
        ++neighbors;
        open_site(row - 1, col, p);
    }
    if (row < N - 1 && is_valid(row + 1, col, p) && p->grid[row + 1][col] == 0) {
        ++neighbors;
        open_site(row + 1, col, p);
    }
    if (col > 0 && is_valid(row, col - 1, p) && p->grid[row][col - 1] == 0) {
        ++neighbors;
        open_site(row, col - 1, p);
    }
    if (col < M - 1 && is_valid(row, col + 1, p) && p->grid[row][col + 1] == 0) {
        ++neighbors;
        open_site(row, col + 1, p);
    }

    return neighbors > 0;
}

void percolate(Percolation* p) {
    for (int i = 0; i < N; ++i) {
        if (p->grid[0][i] == 1) {
            open_site(0, i, p);
            break;
        }
    }
}

int main() {
    Percolation p = {{0}};

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            if (i == 0 || i == N - 1 || j == 0 || j == M - 1) {
                p.grid[i][j] = 1;
            }
        }
    }

    print_grid(&p);
    percolate(&p);
    print_grid(&p);

    return 0;
}