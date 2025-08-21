//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: calm
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define N 9

typedef struct {
    int value;
    bool fixed;
} cell;

typedef cell grid[N][N];

void print_grid(grid g) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", g[i][j].value);
        }
        printf("\n");
    }
}

bool is_valid(grid g, int row, int col, int value) {
    for (int i = 0; i < N; i++) {
        if (g[row][i].value == value) {
            return false;
        }
    }
    for (int j = 0; j < N; j++) {
        if (g[j][col].value == value) {
            return false;
        }
    }
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (g[i][j].value == value) {
                return false;
            }
        }
    }
    return true;
}

bool solve(grid g, int row, int col) {
    if (row == N) {
        return true;
    }
    if (col == N) {
        return solve(g, row + 1, 0);
    }
    if (g[row][col].fixed) {
        return solve(g, row, col + 1);
    }
    for (int value = 1; value <= N; value++) {
        if (is_valid(g, row, col, value)) {
            g[row][col].value = value;
            if (solve(g, row, col + 1)) {
                return true;
            }
        }
    }
    g[row][col].value = 0;
    return false;
}

int main() {
    grid g = {
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}}
    };
    if (solve(g, 0, 0)) {
        print_grid(g);
    } else {
        printf("No solution found\n");
    }
    return 0;
}