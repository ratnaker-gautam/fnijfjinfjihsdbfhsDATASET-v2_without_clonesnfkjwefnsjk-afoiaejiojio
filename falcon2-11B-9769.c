//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to check if a number can be placed at a given position
bool canPlace(int board[9][9], int pos, int num) {
    // Check if the number is already present in the same row
    for (int i = 0; i < 9; i++) {
        if (board[pos/9][i] == num)
            return false;
    }
    
    // Check if the number is already present in the same column
    for (int j = 0; j < 9; j++) {
        if (board[j][pos%9] == num)
            return false;
    }
    
    // Check if the number is already present in the same 3x3 sub-grid
    int rowStart = pos/3*3;
    int colStart = pos%3*3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[rowStart+i][colStart+j] == num)
                return false;
        }
    }
    
    // If the number can be placed, return true
    return true;
}

// Function to solve a Sudoku board
void solveSudoku(int board[9][9]) {
    // Iterate over the board and try to place numbers
    for (int pos = 0; pos < 81; pos++) {
        // Get the current position
        int row = pos/9;
        int col = pos%9;
        
        // Try to place numbers from 1 to 9
        for (int num = 1; num <= 9; num++) {
            // If the number can be placed at the current position,
            // set it as the value and move on to the next position
            if (canPlace(board, pos, num)) {
                board[row][col] = num;
                solveSudoku(board);
                
                // If we couldn't find a number to place, backtrack and try another number
                if (board[row][col] == 0)
                    return;
            }
        }
    }
}

// Function to print a Sudoku board
void printSudoku(int board[9][9]) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Create a 9x9 Sudoku board with all zeros
    int board[9][9] = { {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0} };
    
    // Solve the Sudoku board
    solveSudoku(board);
    
    // Print the solved Sudoku board
    printSudoku(board);
    
    return 0;
}