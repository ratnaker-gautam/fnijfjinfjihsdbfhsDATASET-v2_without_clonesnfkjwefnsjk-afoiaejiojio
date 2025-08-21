//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: optimized
// Sudoku solver in optimized style
#include <stdio.h>
#include <stdlib.h>

#define N 9
#define B 3

// function to check if a number is in the row, column or box
int check(int row, int col, int num, int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num || grid[i][col] == num) {
            return 0;
        }
        int boxRow = row - row % B;
        int boxCol = col - col % B;
        for (int i = boxRow; i < boxRow + B; i++) {
            for (int j = boxCol; j < boxCol + B; j++) {
                if (grid[i][j] == num) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

// function to solve the sudoku puzzle
void solve(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                for (int num = 1; num <= N; num++) {
                    if (check(row, col, num, grid)) {
                        grid[row][col] = num;
                        solve(grid);
                        grid[row][col] = 0;
                    }
                }
                return;
            }
        }
    }
    printf("Solved!\n");
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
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
    solve(grid);
    return 0;
}