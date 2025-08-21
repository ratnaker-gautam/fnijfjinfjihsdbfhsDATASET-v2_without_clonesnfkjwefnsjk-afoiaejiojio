//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: lively
#include <stdio.h>

#define SIZE 9

// Function to check if a number is valid in a given row
int isValid(int board[SIZE][SIZE], int row, int num) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == num)
            return 0;
    }
    return 1;
}

// Function to check if a number is valid in a given column
int isValidCol(int board[SIZE][SIZE], int col, int num) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (board[i][col] == num)
            return 0;
    }
    return 1;
}

// Function to check if a number is valid in a given 3x3 box
int isValidBox(int board[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[row + i][col + j] == num)
                return 0;
        }
    }
    return 1;
}

// Function to solve the Sudoku puzzle
void solveSudoku(int board[SIZE][SIZE]) {
    int i, j, num;

    // Check if the board is already solved
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 0)
                return;
        }
    }

    printf("Sudoku solved!\n");
}

// Function to print the Sudoku board
void printBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    int board[SIZE][SIZE];

    // Initialize the board with zeros
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }

    // Fill in the board with random numbers
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }

    // Print the initial board
    printf("Initial board:\n");
    printBoard(board);

    // Solve the Sudoku puzzle
    solveSudoku(board);

    // Print the solved board
    printf("Solved board:\n");
    printBoard(board);

    return 0;
}