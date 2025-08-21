//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>

#define MAX_DIM 9
#define MAX_DIGIT 9

typedef struct {
    uint8_t grid[MAX_DIM][MAX_DIM];
    uint8_t row[MAX_DIM][MAX_DIM];
    uint8_t col[MAX_DIM][MAX_DIM];
    uint8_t sqr[MAX_DIM][MAX_DIM];
} Sudoku;

bool check_sudoku(Sudoku *sudoku) {
    for (int i = 0; i < MAX_DIM; i++) {
        for (int j = 0; j < MAX_DIM; j++) {
            if (sudoku->grid[i][j] == 0) {
                return false;
            }
        }
    }
    return true;
}

bool check_row(Sudoku *sudoku, int row, int val) {
    for (int i = 0; i < MAX_DIM; i++) {
        if (sudoku->row[row][i] == val) {
            return false;
        }
    }
    return true;
}

bool check_col(Sudoku *sudoku, int col, int val) {
    for (int i = 0; i < MAX_DIM; i++) {
        if (sudoku->col[i][col] == val) {
            return false;
        }
    }
    return true;
}

bool check_sqr(Sudoku *sudoku, int sqr, int val) {
    int row = sqr / MAX_DIM;
    int col = sqr % MAX_DIM;
    for (int i = row * MAX_DIM; i < (row + 1) * MAX_DIM; i++) {
        for (int j = col * MAX_DIM; j < (col + 1) * MAX_DIM; j++) {
            if (sudoku->sqr[i][j] == val) {
                return false;
            }
        }
    }
    return true;
}

bool solve_sudoku(Sudoku *sudoku) {
    for (int i = 0; i < MAX_DIM; i++) {
        for (int j = 0; j < MAX_DIM; j++) {
            if (sudoku->grid[i][j] == 0) {
                for (int k = 1; k <= MAX_DIGIT; k++) {
                    if (check_row(sudoku, i, k) && check_col(sudoku, j, k) && check_sqr(sudoku, i / 3 * 3 + j / 3, k)) {
                        sudoku->grid[i][j] = k;
                        if (solve_sudoku(sudoku)) {
                            return true;
                        } else {
                            sudoku->grid[i][j] = 0;
                        }
                    }
                }
                return false;
            }
        }
    }
    return true;
}

int main() {
    Sudoku sudoku;
    memset(sudoku.grid, 0, sizeof(sudoku.grid));
    memset(sudoku.row, 0, sizeof(sudoku.row));
    memset(sudoku.col, 0, sizeof(sudoku.col));
    memset(sudoku.sqr, 0, sizeof(sudoku.sqr));

    // initialize the sudoku grid
    sudoku.grid[0][0] = 5;
    sudoku.grid[0][1] = 3;
    sudoku.grid[0][2] = 0;
    sudoku.grid[0][3] = 0;
    sudoku.grid[0][4] = 0;
    sudoku.grid[0][5] = 7;
    sudoku.grid[0][6] = 0;
    sudoku.grid[0][7] = 0;
    sudoku.grid[0][8] = 0;

    // solve the sudoku
    if (solve_sudoku(&sudoku)) {
        printf("Sudoku solved!\n");
        for (int i = 0; i < MAX_DIM; i++) {
            for (int j = 0; j < MAX_DIM; j++) {
                printf("%d ", sudoku.grid[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("Sudoku unsolvable.\n");
    }

    return 0;
}