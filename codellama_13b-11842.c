//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 9
#define N2 (N * N)

typedef struct {
    int grid[N2];
    int solved;
} Sudoku;

void print_grid(Sudoku *s) {
    for (int i = 0; i < N2; i++) {
        if (i % N == 0) {
            printf("\n");
        }
        printf("%d ", s->grid[i]);
    }
    printf("\n");
}

void print_grid_values(Sudoku *s) {
    for (int i = 0; i < N2; i++) {
        if (i % N == 0) {
            printf("\n");
        }
        if (s->grid[i] == 0) {
            printf("- ");
        } else {
            printf("%d ", s->grid[i]);
        }
    }
    printf("\n");
}

int is_valid(Sudoku *s, int row, int col, int val) {
    for (int i = 0; i < N2; i++) {
        if (s->grid[i] == val) {
            int row_i = i / N;
            int col_i = i % N;
            if (row == row_i || col == col_i || row - col == row_i - col_i || row + col == row_i + col_i) {
                return 0;
            }
        }
    }
    return 1;
}

int solve(Sudoku *s, int row, int col) {
    if (s->solved) {
        return 1;
    }
    if (row == N && col == 0) {
        s->solved = 1;
        return 1;
    }
    if (s->grid[row * N + col] != 0) {
        return solve(s, row, col + 1);
    }
    for (int i = 1; i <= N; i++) {
        if (is_valid(s, row, col, i)) {
            s->grid[row * N + col] = i;
            if (solve(s, row, col + 1)) {
                return 1;
            }
        }
    }
    s->grid[row * N + col] = 0;
    return 0;
}

int main() {
    Sudoku s = {
        .grid = {0, 0, 0, 0, 0, 0, 0, 0, 0,
                 0, 0, 0, 0, 0, 0, 0, 0, 0,
                 0, 0, 0, 0, 0, 0, 0, 0, 0,
                 0, 0, 0, 0, 0, 0, 0, 0, 0,
                 0, 0, 0, 0, 0, 0, 0, 0, 0,
                 0, 0, 0, 0, 0, 0, 0, 0, 0,
                 0, 0, 0, 0, 0, 0, 0, 0, 0,
                 0, 0, 0, 0, 0, 0, 0, 0, 0,
                 0, 0, 0, 0, 0, 0, 0, 0, 0},
        .solved = 0
    };
    solve(&s, 0, 0);
    print_grid_values(&s);
    return 0;
}