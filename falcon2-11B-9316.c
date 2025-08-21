//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

// define some constants
#define ROWS 9
#define COLS 9

int sudoku_solve(int board[ROWS][COLS], int row, int col);

int main() {
    int board[ROWS][COLS];
    
    // initialize the board with random numbers
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 10 + 1;
        }
    }
    
    int solved = sudoku_solve(board, 0, 0);
    
    if (solved) {
        printf("Solved!\n");
    } else {
        printf("Not solved.\n");
    }
    
    return 0;
}

// recursive function to solve the Sudoku puzzle
int sudoku_solve(int board[ROWS][COLS], int row, int col) {
    // base case: if we have solved all the rows and columns, return true
    if (row == ROWS && col == COLS) {
        return 1;
    }
    
    // if the current cell has a value, we cannot change it
    if (board[row][col]!= 0) {
        return 0;
    }
    
    // try each possible value from 1 to 9
    for (int i = 1; i <= 9; i++) {
        int result = sudoku_solve(board, row, col);
        
        // if the result is true, we have found a solution
        if (result == 1) {
            return 1;
        } else {
            // if the result is false, we try the next possible value
            board[row][col] = i;
        }
    }
    
    // if we have tried all possible values and none of them work, return false
    return 0;
}