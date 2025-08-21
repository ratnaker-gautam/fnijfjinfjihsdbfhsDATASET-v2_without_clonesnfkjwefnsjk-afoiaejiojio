//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: retro
#include <stdio.h>

// function to check if a number is valid in a given sudoku cell
int is_valid_num(int num, int row, int col, int board[][9]) {
    // check if the number is already in the row or column
    for (int i = 0; i < 9; i++) {
        if (board[row][i] == num || board[i][col] == num) {
            return 0; // number is already in the row or column
        }
    }
    // check if the number is already in the 3x3 box
    int box_row = row - row % 3;
    int box_col = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[box_row + i][box_col + j] == num) {
                return 0; // number is already in the 3x3 box
            }
        }
    }
    return 1; // number is valid
}

// function to solve the sudoku puzzle
void solve_sudoku(int board[][9]) {
    int row, col;
    // check each cell of the sudoku puzzle
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            // if the cell is empty and contains a valid number, solve it
            if (board[row][col] == 0 && is_valid_num(board[row][col], row, col, board)) {
                for (int num = 1; num <= 9; num++) {
                    // check if the number is valid for the cell
                    if (is_valid_num(num, row, col, board)) {
                        board[row][col] = num;
                        // recursively solve the remaining cells
                        solve_sudoku(board);
                        // if the puzzle is solved, break the loop
                        if (is_solved(board)) {
                            break;
                        }
                        // if the puzzle is not solved, backtrack and try a different number
                        board[row][col] = 0;
                    }
                }
            }
        }
    }
}

// function to check if the sudoku puzzle is solved
int is_solved(int board[][9]) {
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (board[row][col] == 0) {
                return 0; // puzzle is not solved
            }
        }
    }
    return 1; // puzzle is solved
}

int main() {
    int board[9][9] = { { 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0, 0 } };

    // print the initial sudoku puzzle
    printf("Initial Sudoku Puzzle:\n");
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            printf("%d ", board[row][col]);
        }
        printf("\n");
    }
    printf("\n");

    // solve the sudoku puzzle
    solve_sudoku(board);

    // print the solved sudoku puzzle
    printf("Solved Sudoku Puzzle:\n");
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            printf("%d ", board[row][col]);
        }
        printf("\n");
    }

    return 0;
}