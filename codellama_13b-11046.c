//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: lively
/*
 * A lively Sudoku solver in C
 *
 * This program solves a Sudoku puzzle using a unique approach.
 * It starts by filling in the easy clues, then uses a combination
 * of techniques to find the missing values.
 */

#include <stdio.h>

#define SIZE 9

int puzzle[SIZE][SIZE] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
};

void print_puzzle() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", puzzle[i][j]);
        }
        printf("\n");
    }
}

int find_empty() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (puzzle[i][j] == 0) {
                return 1;
            }
        }
    }
    return 0;
}

int check_row(int row, int num) {
    for (int i = 0; i < SIZE; i++) {
        if (puzzle[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

int check_col(int col, int num) {
    for (int i = 0; i < SIZE; i++) {
        if (puzzle[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

int check_square(int row, int col, int num) {
    int square_row = row - row % 3;
    int square_col = col - col % 3;
    for (int i = square_row; i < square_row + 3; i++) {
        for (int j = square_col; j < square_col + 3; j++) {
            if (puzzle[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

int solve_sudoku() {
    while (find_empty()) {
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (puzzle[i][j] == 0) {
                    for (int num = 1; num <= 9; num++) {
                        if (check_row(i, num) && check_col(j, num) && check_square(i, j, num)) {
                            puzzle[i][j] = num;
                            if (solve_sudoku()) {
                                return 1;
                            }
                            puzzle[i][j] = 0;
                        }
                    }
                    return 0;
                }
            }
        }
    }
    return 1;
}

int main() {
    solve_sudoku();
    print_puzzle();
    return 0;
}