//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: grateful
#include <stdio.h>

#define MAX_N 9
#define MAX_M 9

void print_grid(int grid[MAX_N][MAX_M], int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void fill_grid(int grid[MAX_N][MAX_M], int n, int m) {
    int row, col;
    for (row = 0; row < n; row++) {
        for (col = 0; col < m; col++) {
            if (grid[row][col] == 0) {
                for (int i = 1; i <= n; i++) {
                    if (is_safe(grid, n, m, row, col, i)) {
                        grid[row][col] = i;
                        fill_grid(grid, n, m);
                        break;
                    }
                }
                if (grid[row][col] == 0) {
                    printf("No solution found\n");
                    return;
                }
            }
        }
    }
}

int is_safe(int grid[MAX_N][MAX_M], int n, int m, int row, int col, int num) {
    int i, j;
    for (i = 0; i < row; i++) {
        for (j = 0; j < col; j++) {
            if (grid[i][j] == num || (i!= row - 1 && grid[i + 1][j] == num) || (j!= col - 1 && grid[i][j + 1] == num) || (i!= row - 1 && j!= col - 1 && grid[i + 1][j + 1] == num)) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int grid[MAX_N][MAX_M] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0, 0, 0, 0, 0}};
    int n = MAX_N;
    int m = MAX_M;
    fill_grid(grid, n, m);
    print_grid(grid, n, m);
    return 0;
}