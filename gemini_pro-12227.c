//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define N 9

int grid[N][N];
int rows[N][N];
int cols[N][N];
int boxes[N][N];

int is_safe(int row, int col, int num) {
    return !rows[row][num] && !cols[col][num] && !boxes[3 * (row / 3) + col / 3][num];
}

int solve_sudoku(int row, int col) {
    if (row == N) {
        return 1;
    }

    if (col == N) {
        return solve_sudoku(row + 1, 0);
    }

    if (grid[row][col] != 0) {
        return solve_sudoku(row, col + 1);
    }

    for (int num = 1; num <= N; num++) {
        if (is_safe(row, col, num)) {
            grid[row][col] = num;
            rows[row][num] = 1;
            cols[col][num] = 1;
            boxes[3 * (row / 3) + col / 3][num] = 1;
            if (solve_sudoku(row, col + 1)) {
                return 1;
            }
            grid[row][col] = 0;
            rows[row][num] = 0;
            cols[col][num] = 0;
            boxes[3 * (row / 3) + col / 3][num] = 0;
        }
    }

    return 0;
}

int main() {
    // Initialize the grid
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0;
            rows[i][j] = 0;
            cols[i][j] = 0;
            boxes[i][j] = 0;
        }
    }

    // Read the grid from the user
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            scanf("%d", &grid[i][j]);
            if (grid[i][j] != 0) {
                rows[i][grid[i][j]] = 1;
                cols[j][grid[i][j]] = 1;
                boxes[3 * (i / 3) + j / 3][grid[i][j]] = 1;
            }
        }
    }

    // Solve the sudoku
    if (solve_sudoku(0, 0)) {
        // Print the solution
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("No solution exists\n");
    }

    return 0;
}