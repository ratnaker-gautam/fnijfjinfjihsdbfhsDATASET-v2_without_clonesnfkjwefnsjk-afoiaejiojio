//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Sudoku board
int board[9][9];

// Function to print the Sudoku board
void printBoard() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the Sudoku board is valid
int isValidBoard() {
    // Check each row
    for (int i = 0; i < 9; i++) {
        int row[10] = {0};  // To keep track of the numbers in the row
        for (int j = 0; j < 9; j++) {
            if (row[board[i][j]] == 1) return 0;
            row[board[i][j]] = 1;
        }
    }

    // Check each column
    for (int i = 0; i < 9; i++) {
        int col[10] = {0};  // To keep track of the numbers in the column
        for (int j = 0; j < 9; j++) {
            if (col[board[j][i]] == 1) return 0;
            col[board[j][i]] = 1;
        }
    }

    // Check each 3x3 subgrid
    for (int i = 0; i < 9; i += 3) {
        for (int j = 0; j < 9; j += 3) {
            int subgrid[10] = {0};  // To keep track of the numbers in the subgrid
            for (int k = 0; k < 3; k++) {
                for (int l = 0; l < 3; l++) {
                    if (subgrid[board[i+k][j+l]] == 1) return 0;
                    subgrid[board[i+k][j+l]] = 1;
                }
            }
        }
    }

    return 1;
}

// Function to solve the Sudoku board
int solveBoard() {
    // Loop through the board
    // Notice that we start from (0, 0) and then increment the row and column
    int row = 0, col = 0;
    while (row < 9 && col < 9) {
        // If the current cell is empty
        if (board[row][col] == 0) {
            // Try numbers from 1 to 9
            for (int num = 1; num <= 9; num++) {
                // Check if the number is valid
                board[row][col] = num;
                if (isValidBoard()) {
                    // If the number is valid, move on to the next cell
                    if (col == 8) {
                        col = 0;
                        row++;
                    } else {
                        col++;
                    }
                } else {
                    // If the number is not valid, reset the cell to 0 and try the next number
                    board[row][col] = 0;
                }
            }

            // If the number is not valid, go back to the previous cell
            if (col == 8 && row > 0) {
                col = 0;
                row--;
            }
        } else {
            // If the current cell is not empty, move on to the next cell
            if (col == 8) {
                col = 0;
                row++;
            } else {
                col++;
            }
        }
    }

    // If the board is solved, return 1
    if (isValidBoard()) return 1;

    // If the board is not solved, return 0
    return 0;
}

// Function to generate a random Sudoku board
void generateBoard() {
    // Seed the random number generator
    srand(time(NULL));

    // Loop through the board
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            // Generate a random number between 1 and 9
            int num = rand() % 9 + 1;

            // Check if the number is valid
            board[i][j] = num;
            if (!isValidBoard()) {
                // If the number is not valid, reset the cell to 0
                board[i][j] = 0;
            }
        }
    }

    // Solve the board
    solveBoard();
}

// Main function
int main() {
    // Generate a random Sudoku board
    generateBoard();

    // Print the board
    printBoard();

    return 0;
}