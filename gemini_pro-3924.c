//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: beginner-friendly
#include <stdio.h>
#include <stdbool.h>

#define PUZZLE_SIZE 9

int puzzle[PUZZLE_SIZE][PUZZLE_SIZE];
bool solved;

bool is_safe(int row, int col, int num) {
    for (int i = 0; i < PUZZLE_SIZE; i++) {
        if (puzzle[row][i] == num || puzzle[i][col] == num) {
            return false;
        }
    }

    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = 3 * box_row; i < 3 * box_row + 3; i++) {
        for (int j = 3 * box_col; j < 3 * box_col + 3; j++) {
            if (puzzle[i][j] == num) {
                return false;
            }
        }
    }

    return true;
}

bool solve_sudoku() {
    int row, col;

    for (row = 0; row < PUZZLE_SIZE; row++) {
        for (col = 0; col < PUZZLE_SIZE; col++) {
            if (puzzle[row][col] == 0) {
                for (int num = 1; num <= PUZZLE_SIZE; num++) {
                    if (is_safe(row, col, num)) {
                        puzzle[row][col] = num;
                        if (solve_sudoku()) {
                            return true;
                        }
                        puzzle[row][col] = 0;
                    }
                }
                return false;
            }
        }
    }

    solved = true;
    return true;
}

void print_sudoku() {
    for (int i = 0; i < PUZZLE_SIZE; i++) {
        for (int j = 0; j < PUZZLE_SIZE; j++) {
            printf("%d ", puzzle[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Input the puzzle here
    puzzle[0][0] = 5;
    puzzle[0][1] = 3;
    puzzle[0][2] = 0;
    puzzle[0][3] = 0;
    puzzle[0][4] = 7;
    puzzle[0][5] = 0;
    puzzle[0][6] = 0;
    puzzle[0][7] = 0;
    puzzle[0][8] = 0;

    puzzle[1][0] = 6;
    puzzle[1][1] = 0;
    puzzle[1][2] = 0;
    puzzle[1][3] = 1;
    puzzle[1][4] = 9;
    puzzle[1][5] = 5;
    puzzle[1][6] = 0;
    puzzle[1][7] = 0;
    puzzle[1][8] = 0;

    puzzle[2][0] = 0;
    puzzle[2][1] = 9;
    puzzle[2][2] = 8;
    puzzle[2][3] = 0;
    puzzle[2][4] = 0;
    puzzle[2][5] = 0;
    puzzle[2][6] = 0;
    puzzle[2][7] = 6;
    puzzle[2][8] = 0;

    puzzle[3][0] = 8;
    puzzle[3][1] = 0;
    puzzle[3][2] = 0;
    puzzle[3][3] = 0;
    puzzle[3][4] = 6;
    puzzle[3][5] = 0;
    puzzle[3][6] = 0;
    puzzle[3][7] = 0;
    puzzle[3][8] = 3;

    puzzle[4][0] = 4;
    puzzle[4][1] = 0;
    puzzle[4][2] = 0;
    puzzle[4][3] = 8;
    puzzle[4][4] = 0;
    puzzle[4][5] = 3;
    puzzle[4][6] = 0;
    puzzle[4][7] = 0;
    puzzle[4][8] = 1;

    puzzle[5][0] = 7;
    puzzle[5][1] = 0;
    puzzle[5][2] = 0;
    puzzle[5][3] = 0;
    puzzle[5][4] = 2;
    puzzle[5][5] = 0;
    puzzle[5][6] = 0;
    puzzle[5][7] = 0;
    puzzle[5][8] = 6;

    puzzle[6][0] = 0;
    puzzle[6][1] = 6;
    puzzle[6][2] = 0;
    puzzle[6][3] = 0;
    puzzle[6][4] = 0;
    puzzle[6][5] = 0;
    puzzle[6][6] = 2;
    puzzle[6][7] = 8;
    puzzle[6][8] = 0;

    puzzle[7][0] = 0;
    puzzle[7][1] = 0;
    puzzle[7][2] = 0;
    puzzle[7][3] = 4;
    puzzle[7][4] = 1;
    puzzle[7][5] = 9;
    puzzle[7][6] = 0;
    puzzle[7][7] = 0;
    puzzle[7][8] = 5;

    puzzle[8][0] = 0;
    puzzle[8][1] = 0;
    puzzle[8][2] = 0;
    puzzle[8][3] = 0;
    puzzle[8][4] = 8;
    puzzle[8][5] = 0;
    puzzle[8][6] = 0;
    puzzle[8][7] = 7;
    puzzle[8][8] = 9;

    // Solve the puzzle
    if (solve_sudoku()) {
        printf("Solution:\n");
        print_sudoku();
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}