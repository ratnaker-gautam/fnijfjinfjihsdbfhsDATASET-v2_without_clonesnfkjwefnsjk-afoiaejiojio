//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 9
#define ROWS 9
#define COLS 9

// Function to print the Sudoku board
void printBoard(int board[ROWS][COLS]) {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a value is valid for a given row, column and 3x3 box
bool isValid(int board[ROWS][COLS], int row, int col, int value) {
    for(int i=0; i<ROWS; i++) {
        if(board[i][col] == value)
            return false;
    }
    for(int i=0; i<COLS; i++) {
        if(board[row][i] == value)
            return false;
    }
    int boxRow = row - row%3;
    int boxCol = col - col%3;
    for(int i=boxRow; i<boxRow+3; i++) {
        for(int j=boxCol; j<boxCol+3; j++) {
            if(board[i][j] == value)
                return false;
        }
    }
    return true;
}

// Function to solve the Sudoku board using backtracking
bool solveBoard(int board[ROWS][COLS]) {
    int emptyRow, emptyCol;
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            if(board[i][j] == 0) {
                emptyRow = i;
                emptyCol = j;
                break;
            }
        }
    }
    if(emptyRow == -1 && emptyCol == -1) {
        return true;
    }
    for(int value=1; value<=SIZE; value++) {
        if(isValid(board, emptyRow, emptyCol, value)) {
            board[emptyRow][emptyCol] = value;
            if(solveBoard(board))
                return true;
            board[emptyRow][emptyCol] = 0;
        }
    }
    return false;
}

// Function to generate a random Sudoku board
void generateBoard(int board[ROWS][COLS]) {
    srand(time(NULL));
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            board[i][j] = rand()%SIZE + 1;
        }
    }
}

// Main function
int main() {
    int board[ROWS][COLS];
    generateBoard(board);
    printBoard(board);
    solveBoard(board);
    printBoard(board);
    return 0;
}