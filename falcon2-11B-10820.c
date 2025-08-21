//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: Cryptic
#include <stdio.h>

#define MAX_SIZE 9

int sudoku_board[MAX_SIZE][MAX_SIZE];

void print_board(int board[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int solve_sudoku(int board[MAX_SIZE][MAX_SIZE]) {
    // Check if puzzle is already solved
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == 0) {
                return 0; // Puzzle is unsolvable
            }
        }
    }

    // Find empty square
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == 0) {
                // Try all numbers 1-9
                for (int num = 1; num <= 9; num++) {
                    // Check if current number is valid
                    if (is_valid(board, i, j, num)) {
                        // Update board and recursively solve the puzzle
                        board[i][j] = num;
                        if (solve_sudoku(board)) {
                            return 1; // Puzzle is solvable
                        } else {
                            // If recursive call did not solve the puzzle, undo the current number assignment
                            board[i][j] = 0;
                        }
                    }
                }
                // If no number is valid, puzzle is unsolvable
                return 0;
            }
        }
    }

    // Puzzle is solvable
    return 1;
}

int is_valid(int board[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    // Check if number is already in the same row or column
    for (int i = 0; i < MAX_SIZE; i++) {
        if (board[row][i] == num || board[i][col] == num) {
            return 0; // Number is not valid
        }
    }

    // Check if number is already in the same 3x3 grid
    int box_row = row - row % 3;
    int box_col = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[box_row + i][box_col + j] == num) {
                return 0; // Number is not valid
            }
        }
    }

    // Number is valid
    return 1;
}

int main() {
    int board[MAX_SIZE][MAX_SIZE] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0, 0, 0, 0, 0}};

    if (solve_sudoku(board)) {
        print_board(board);
    } else {
        printf("Puzzle is unsolvable.\n");
    }

    return 0;
}