//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

// Function to initialize the Sudoku board
void initBoard(int board[SIZE][SIZE]) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

// Function to print the Sudoku board
void printBoard(int board[SIZE][SIZE]) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid in a row
int isValidRow(int board[SIZE][SIZE], int row, int num) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        if(board[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a column
int isValidCol(int board[SIZE][SIZE], int col, int num) {
    int i;
    for(i=0; i<SIZE; i++) {
        if(board[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a 3x3 box
int isValidBox(int board[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    int boxRow = row - row%3;
    int boxCol = col - col%3;
    for(i=boxRow; i<boxRow+3; i++) {
        for(j=boxCol; j<boxCol+3; j++) {
            if(board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku puzzle
int solveSudoku(int board[SIZE][SIZE]) {
    int i, j, num;
    int count = 0;
    srand(time(NULL));
    while(count < SIZE*SIZE) {
        i = rand()%SIZE;
        j = rand()%SIZE;
        if(board[i][j] == 0) {
            num = rand()%9 + 1;
            if(isValidRow(board, i, num) && isValidCol(board, j, num) && isValidBox(board, i, j, num)) {
                board[i][j] = num;
                count++;
            }
        }
    }
    return 1;
}

// Main function
int main() {
    int board[SIZE][SIZE];
    initBoard(board);
    solveSudoku(board);
    printBoard(board);
    return 0;
}