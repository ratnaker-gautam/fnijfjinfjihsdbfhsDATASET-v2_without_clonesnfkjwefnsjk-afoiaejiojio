//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int board[9][9] = {0};
    int row, col, num;
    int solved = 0;
    char input[100][100] = {0};
    int i, j;

    // Prompt user for input
    printf("Enter the 9x9 Sudoku board as a string of 81 digits:\n");
    fgets(input, sizeof(input), stdin);

    // Parse the input string and store in the board array
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            sscanf(input + 81 * i + j * 9 + 1, "%d", &num);
            board[i][j] = num;
        }
    }

    // Solve the Sudoku puzzle
    solve(board);

    // Print the solved board
    printf("\nSolved Sudoku Board:\n");
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            printf("%3d", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}

// Recursive function to solve the Sudoku puzzle
void solve(int board[9][9]) {
    int row, col, num;

    // Find an empty cell in the board
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (board[row][col] == 0) {
                break;
            }
        }

        if (col == 9) {
            // No empty cell found
            return;
        }

        // Try all possible numbers from 1 to 9
        for (num = 1; num <= 9; num++) {
            // Check if the number is valid
            if (isValid(board, row, col, num)) {
                // Update the board with the valid number
                board[row][col] = num;

                // Recursively solve the next empty cell
                solve(board);

                // Backtrack if the number is not valid
                if (!isValid(board, row, col, num)) {
                    board[row][col] = 0;
                }
            }
        }
    }
}

// Check if a number is valid in a specific cell
int isValid(int board[9][9], int row, int col, int num) {
    int i, j;

    // Check if the number is already present in the same row
    for (i = 0; i < 9; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }

    // Check if the number is already present in the same column
    for (j = 0; j < 9; j++) {
        if (board[j][col] == num) {
            return 0;
        }
    }

    // Check if the number is already present in the same 3x3 subgrid
    int subgrid_row = (row / 3) * 3;
    int subgrid_col = (col / 3) * 3;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[subgrid_row + i][subgrid_col + j] == num) {
                return 0;
            }
        }
    }

    return 1;
}