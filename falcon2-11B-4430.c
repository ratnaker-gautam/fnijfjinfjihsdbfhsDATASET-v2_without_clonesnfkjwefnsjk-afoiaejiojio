//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int row;
    int col;
} Cell;

typedef struct {
    Cell cells[9];
    int puzzle[9][9];
    int solved[9][9];
} Sudoku;

void print_puzzle(Sudoku *sudoku) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d", sudoku->puzzle[i][j]);
            if (j < 8) {
                printf(" ");
            } else {
                printf("\n");
            }
        }
    }
}

void print_solved_puzzle(Sudoku *sudoku) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d", sudoku->solved[i][j]);
            if (j < 8) {
                printf(" ");
            } else {
                printf("\n");
            }
        }
    }
}

void create_puzzle(Sudoku *sudoku) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (sudoku->puzzle[i][j] == 0) {
                sudoku->puzzle[i][j] = (i + j + 1) % 10;
                sudoku->solved[i][j] = sudoku->puzzle[i][j];
            }
        }
    }
}

void solve_sudoku(Sudoku *sudoku) {
    int row, col, val;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (sudoku->solved[i][j] == 0) {
                for (int k = 1; k <= 9; k++) {
                    if (is_valid(sudoku, i, j, k)) {
                        sudoku->solved[i][j] = k;
                        solve_sudoku(sudoku);
                        if (check_solution(sudoku)) {
                            return;
                        }
                        sudoku->solved[i][j] = 0;
                    }
                }
                return;
            }
        }
    }
}

int is_valid(Sudoku *sudoku, int row, int col, int val) {
    int n = 9;
    for (int i = 0; i < 9; i++) {
        if (sudoku->solved[row][i] == val || sudoku->solved[i][col] == val || sudoku->solved[3 * (row / 3) + i / 3][3 * (col / 3) + i % 3] == val) {
            return 0;
        }
    }
    return 1;
}

int check_solution(Sudoku *sudoku) {
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (sudoku->solved[i][j]!= sudoku->puzzle[i][j]) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    Sudoku sudoku;
    create_puzzle(&sudoku);
    solve_sudoku(&sudoku);
    print_solved_puzzle(&sudoku);
    return 0;
}