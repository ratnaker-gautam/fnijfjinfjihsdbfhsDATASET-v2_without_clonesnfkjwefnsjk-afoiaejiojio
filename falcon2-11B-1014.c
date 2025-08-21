//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the size of the Sudoku board
#define BOARD_SIZE 9

// Define the Sudoku board as a 2D array of integers
int sudoku_board[BOARD_SIZE][BOARD_SIZE];

// Function to check if a given number can be placed in a given cell
bool can_place(int num, int row, int col) {
    // Check if the cell is already filled
    if (sudoku_board[row][col]!= 0) {
        return false;
    }
    
    // Check if the number can be placed in the same row or column
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (sudoku_board[row][i] == num || sudoku_board[i][col] == num) {
            return false;
        }
    }
    
    // Check if the number can be placed in the same 3x3 subgrid
    int subgrid_row = row / 3;
    int subgrid_col = col / 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (sudoku_board[subgrid_row * 3 + i][subgrid_col * 3 + j] == num) {
                return false;
            }
        }
    }
    
    return true;
}

// Function to solve the Sudoku puzzle
void solve_sudoku(int row, int col, int num) {
    // Base case: if all cells are filled, we have solved the puzzle
    if (row == BOARD_SIZE && col == BOARD_SIZE) {
        return;
    }
    
    // If the current cell is empty, try placing the current number in it
    if (sudoku_board[row][col] == 0) {
        sudoku_board[row][col] = num;
        
        // Try all possible numbers for the next cell
        for (int i = 1; i <= 9; i++) {
            if (can_place(i, row + 1, col + 1)) {
                solve_sudoku(row + 1, col + 1, i);
            }
        }
        
        // If we couldn't place the current number in the next cell, backtrack
        sudoku_board[row][col] = 0;
    }
}

// Main function to test the solver
int main() {
    // Initialize the Sudoku board with empty cells
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            sudoku_board[i][j] = 0;
        }
    }
    
    // Solve the Sudoku puzzle
    solve_sudoku(0, 0, 1);
    
    // Print the solved Sudoku board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", sudoku_board[i][j]);
        }
        printf("\n");
    }
    
    return 0;
}