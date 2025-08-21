//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9
#define M 10

typedef struct {
    int rows[N][N];
} Sudoku;

void print_sudoku(Sudoku *sudoku) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", sudoku->rows[i][j]);
        }
        printf("\n");
    }
}

int is_valid(Sudoku *sudoku, int row, int col, int num) {
    // check row
    for (int i = 0; i < N; i++) {
        if (sudoku->rows[row][i] == num) {
            return 0;
        }
    }

    // check column
    for (int i = 0; i < N; i++) {
        if (sudoku->rows[i][col] == num) {
            return 0;
        }
    }

    // check 3x3 block
    int block_row = row - row % 3;
    int block_col = col - col % 3;
    for (int i = block_row; i < block_row + 3; i++) {
        for (int j = block_col; j < block_col + 3; j++) {
            if (sudoku->rows[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

int solve(Sudoku *sudoku) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            if (sudoku->rows[row][col] == 0) {
                for (int num = 1; num <= M; num++) {
                    if (is_valid(sudoku, row, col, num)) {
                        sudoku->rows[row][col] = num;
                        if (solve(sudoku)) {
                            return 1;
                        }
                        sudoku->rows[row][col] = 0;
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    Sudoku sudoku;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            sudoku.rows[i][j] = 0;
        }
    }

    solve(&sudoku);
    print_sudoku(&sudoku);

    return 0;
}