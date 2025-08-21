//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

// Define the Sudoku board
typedef struct {
    int board[9][9];
    int row[9];
    int col[9];
} Sudoku;

// Function to check if a cell is empty
int isEmpty(int row, int col, Sudoku* board) {
    return (board->board[row][col] == 0);
}

// Function to check if a cell is valid
int isValid(int row, int col, int value, Sudoku* board) {
    int n, m;

    // Check row
    for (n = 0; n < 9; n++) {
        if (board->board[row][n] == value) {
            return 0;
        }
    }

    // Check column
    for (m = 0; m < 9; m++) {
        if (board->board[m][col] == value) {
            return 0;
        }
    }

    // Check sub-box
    int r, c;
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++) {
            if (board->board[r * 3 + col][c * 3 + row] == value) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to solve the Sudoku board
int solveSudoku(Sudoku* board) {
    int row, col;
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (isEmpty(row, col, board)) {
                for (int value = 1; value <= 9; value++) {
                    if (isValid(row, col, value, board)) {
                        board->board[row][col] = value;
                        if (solveSudoku(board)) {
                            return 1;
                        }

                        // Backtrack if no solution found
                        board->board[row][col] = 0;
                    }
                }
            }
        }
    }

    return 0;
}

// Function to print the Sudoku board
void printSudoku(Sudoku* board) {
    int row, col;
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            printf("%3d", board->board[row][col]);
            if (col % 3 == 2) {
                printf("\n");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Sudoku board;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            board.board[i][j] = i * 9 + j + 1;
        }
    }

    solveSudoku(&board);
    printSudoku(&board);

    return 0;
}