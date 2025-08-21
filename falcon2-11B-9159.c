//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: unmistakable
#include <stdio.h>

// Helper function to check if a number is valid in a Sudoku board
int isValid(int board[], int row, int col, int num) {
    int i, j;
    for (i = 0; i < 9; i++) {
        if (board[i] == num && (row / 3 * 3 + col / 3)!= i / 3) {
            return 0;
        }
        for (j = 0; j < 9; j++) {
            if (board[j] == num && (row / 3 * 3 + col / 3) == j / 3) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve a Sudoku board
void solveSudoku(int board[9][9], int row, int col) {
    int num;
    if (row == 9) {
        return;
    }
    if (col == 9) {
        col = 0;
        row++;
    }
    for (num = 1; num <= 9; num++) {
        if (isValid(board, row, col, num)) {
            board[row][col] = num;
            solveSudoku(board, row, col + 1);
            if (col == 9) {
                break;
            }
            board[row][col] = 0;
        }
    }
}

// Driver program to test the function
int main() {
    int board[9][9] = {{0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0,0}};
    solveSudoku(board, 0, 0);
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            printf("%d", board[i][j]);
            if (j == 2) {
                printf("\n");
            }
        }
    }
    return 0;
}