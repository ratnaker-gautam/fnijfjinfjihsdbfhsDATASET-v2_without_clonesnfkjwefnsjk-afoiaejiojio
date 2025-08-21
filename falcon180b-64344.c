//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MAX_NUM 9

// Define the Sudoku board
char board[MAX_SIZE][MAX_SIZE];

// Define the function to initialize the board
void initBoard() {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = '0';
        }
    }
}

// Define the function to print the board
void printBoard() {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Define the function to check if a number is valid in a row
int isValidInRow(int row, int num) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

// Define the function to check if a number is valid in a column
int isValidInCol(int col, int num) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Define the function to check if a number is valid in a 3x3 box
int isValidInBox(int row, int col, int num) {
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[boxRow + i][boxCol + j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Define the function to solve the Sudoku puzzle
int solveSudoku() {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == '0') {
                int num = 1;
                while (!isValidInRow(i, num) ||!isValidInCol(j, num) ||!isValidInBox(i - i % 3, j - j % 3, num)) {
                    num++;
                }
                board[i][j] = num + '0';
            }
        }
    }
    return 1;
}

// Define the main function
int main() {
    srand(time(NULL));
    initBoard();
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = rand() % MAX_NUM + '0';
        }
    }
    printBoard();
    solveSudoku();
    printBoard();
    return 0;
}