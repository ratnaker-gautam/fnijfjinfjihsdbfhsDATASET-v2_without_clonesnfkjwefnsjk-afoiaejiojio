//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define N 9

typedef struct {
    int num;
    int count;
} Cell;

void print_sudoku(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        if (i % 3 == 0) printf("------------------------\n");
        for (int j = 0; j < N; j++) {
            if (j % 3 == 0) printf("| ");
            printf("%d ", grid[i][j]);
        }
        printf("|\n");
    }
    printf("------------------------\n");
}

int is_valid(int grid[N][N], int row, int col, int num) {
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num) return 0;
        if (grid[i][col] == num) return 0;
    }

    int box_row = row / 3;
    int box_col = col / 3;

    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (grid[i][j] == num) return 0;
        }
    }

    return 1;
}

int solve_sudoku(int grid[N][N]) {
    Cell cells[81];
    int count = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 0) {
                cells[count].num = i * N + j;
                cells[count].count = 0;
                for (int k = 1; k <= N; k++) {
                    if (is_valid(grid, i, j, k)) cells[count].count++;
                }
                count++;
            }
        }
    }

    while (count > 0) {
        int min_count = N + 1;
        int min_index = -1;

        for (int i = 0; i < count; i++) {
            if (cells[i].count < min_count && cells[i].count > 0) {
                min_count = cells[i].count;
                min_index = i;
            }
        }

        if (min_index == -1) return 0;

        int row = cells[min_index].num / N;
        int col = cells[min_index].num % N;

        for (int k = 1; k <= N; k++) {
            if (is_valid(grid, row, col, k)) {
                grid[row][col] = k;

                for (int i = 0; i < count; i++) {
                    if (cells[i].num / N == row) {
                        cells[i].count--;
                    }
                    if (cells[i].num % N == col) {
                        cells[i].count--;
                    }

                    int box_row = row / 3;
                    int box_col = col / 3;

                    if (cells[i].num / N >= box_row * 3 && cells[i].num / N < box_row * 3 + 3 && cells[i].num % N >= box_col * 3 && cells[i].num % N < box_col * 3 + 3) {
                        cells[i].count--;
                    }
                }

                if (solve_sudoku(grid)) return 1;
                else grid[row][col] = 0;
            }
        }

        cells[min_index].count = 0;
        count--;
    }

    return 1;
}

int main() {
    int grid[N][N] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    if (solve_sudoku(grid)) {
        print_sudoku(grid);
    } else {
        printf("No solution found!\n");
    }

    return 0;
}