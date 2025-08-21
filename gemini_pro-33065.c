//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 9

// A 2D array to store the Sudoku board
int board[BOARD_SIZE][BOARD_SIZE];

// A function to check if a number is valid in a given cell
int is_valid(int row, int col, int num)
{
    // Check if the number is already present in the row
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }

    // Check if the number is already present in the column
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }

    // Check if the number is already present in the 3x3 box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }

    // If none of the above conditions are met, the number is valid
    return 1;
}

// A recursive function to solve the Sudoku board
int solve_sudoku(int row, int col)
{
    // If we have reached the end of the board, the puzzle is solved
    if (row == BOARD_SIZE - 1 && col == BOARD_SIZE) {
        return 1;
    }

    // If we have reached the end of a row, move to the next row
    if (col == BOARD_SIZE) {
        row++;
        col = 0;
    }

    // If the current cell is already filled, move to the next cell
    if (board[row][col] != 0) {
        return solve_sudoku(row, col + 1);
    }

    // Try all possible numbers for the current cell
    for (int num = 1; num <= BOARD_SIZE; num++) {
        // If the number is valid, fill the cell and move to the next cell
        if (is_valid(row, col, num)) {
            board[row][col] = num;
            if (solve_sudoku(row, col + 1)) {
                return 1;
            }
            // If the number is not valid, reset the cell and try the next number
            else {
                board[row][col] = 0;
            }
        }
    }

    // If none of the numbers are valid, the puzzle is unsolvable
    return 0;
}

// A function to print the Sudoku board
void print_board()
{
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    // Initialize the Sudoku board with the given values
    board[0][0] = 5;
    board[0][1] = 3;
    board[0][4] = 6;
    board[1][0] = 6;
    board[1][3] = 1;
    board[1][4] = 7;
    board[2][1] = 7;
    board[2][5] = 9;
    board[2][8] = 1;
    board[3][2] = 1;
    board[3][5] = 2;
    board[4][0] = 7;
    board[4][4] = 3;
    board[4][8] = 4;
    board[5][2] = 2;
    board[5][6] = 6;
    board[6][1] = 8;
    board[6][4] = 9;
    board[6][7] = 3;
    board[7][0] = 1;
    board[7][3] = 4;
    board[7][5] = 5;
    board[7][8] = 7;
    board[8][4] = 2;
    board[8][7] = 8;

    // Solve the Sudoku board
    if (solve_sudoku(0, 0)) {
        // Print the solved board
        print_board();
    } else {
        printf("The puzzle is unsolvable.");
    }

    return 0;
}