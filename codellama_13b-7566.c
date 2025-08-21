//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: Alan Turing
/*
 * Sudoku Solver
 * A unique C Sudoku solver example program in an Alan Turing style.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROW 9
#define COL 9
#define BOX 3

// Function to print the Sudoku board
void printBoard(int board[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a value can be placed in a cell
int isSafe(int board[ROW][COL], int row, int col, int value) {
    // Check if the value is already in the row
    for (int i = 0; i < COL; i++) {
        if (board[row][i] == value) {
            return 0;
        }
    }
    // Check if the value is already in the column
    for (int i = 0; i < ROW; i++) {
        if (board[i][col] == value) {
            return 0;
        }
    }
    // Check if the value is already in the 3x3 box
    int boxRowStart = (row / BOX) * BOX;
    int boxColStart = (col / BOX) * BOX;
    for (int i = boxRowStart; i < boxRowStart + BOX; i++) {
        for (int j = boxColStart; j < boxColStart + BOX; j++) {
            if (board[i][j] == value) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku board
void solveSudoku(int board[ROW][COL]) {
    for (int row = 0; row < ROW; row++) {
        for (int col = 0; col < COL; col++) {
            // Check if the cell is empty
            if (board[row][col] == 0) {
                // Check if the cell is safe
                for (int value = 1; value <= 9; value++) {
                    if (isSafe(board, row, col, value)) {
                        board[row][col] = value;
                        solveSudoku(board);
                        board[row][col] = 0;
                    }
                }
                return;
            }
        }
    }
    // Print the Sudoku board if it is solved
    printBoard(board);
}

int main() {
    int board[ROW][COL] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
    };
    solveSudoku(board);
    return 0;
}