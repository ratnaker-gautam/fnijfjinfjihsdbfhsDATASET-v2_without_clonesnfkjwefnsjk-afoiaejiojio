//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: brave
#include <stdio.h>
#include <stdbool.h>

#define ROWS 9
#define COLS 9

typedef struct {
    bool visited[ROWS][COLS];
} Sudoku;

bool is_valid(Sudoku sudoku, int row, int col, int num) {
    for (int i = 0; i < ROWS; i++) {
        if (sudoku.visited[row][i] && sudoku.visited[i][col]) {
            return false;
        }
        if (sudoku.visited[row][col] == num || num == 0) {
            return false;
        }
    }
    for (int i = 0; i < COLS; i++) {
        if (sudoku.visited[i][col] == num || num == 0) {
            return false;
        }
    }
    int box_row = row - (row % 3);
    int box_col = col - (col % 3);
    for (int i = 0; i < ROWS; i++) {
        if (sudoku.visited[box_row][i] == num || num == 0) {
            return false;
        }
    }
    for (int i = 0; i < COLS; i++) {
        if (sudoku.visited[i][box_col] == num || num == 0) {
            return false;
        }
    }
    return true;
}

bool solve_sudoku(Sudoku sudoku) {
    bool solved = true;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (!sudoku.visited[i][j]) {
                for (int num = 1; num <= 9; num++) {
                    if (is_valid(sudoku, i, j, num)) {
                        sudoku.visited[i][j] = num;
                        if (solve_sudoku(sudoku)) {
                            return true;
                        }
                        sudoku.visited[i][j] = 0;
                    }
                }
                solved = false;
                break;
            }
        }
        if (!solved) {
            break;
        }
    }
    return solved;
}

int main() {
    Sudoku sudoku = { { { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 } } };

    if (solve_sudoku(sudoku)) {
        printf("Sudoku solved!\n");
    } else {
        printf("Sudoku not solved.\n");
    }
    return 0;
}