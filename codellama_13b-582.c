//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: medieval
// A unique C Sudoku solver example program in a medieval style

#include <stdio.h>
#include <stdlib.h>

// Function to check if a given number is in the row
int checkRow(int row, int num, int puzzle[9][9]) {
    for (int i = 0; i < 9; i++) {
        if (puzzle[row][i] == num) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a given number is in the column
int checkCol(int col, int num, int puzzle[9][9]) {
    for (int i = 0; i < 9; i++) {
        if (puzzle[i][col] == num) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a given number is in the 3x3 sub-grid
int checkSubGrid(int row, int col, int num, int puzzle[9][9]) {
    int r = row - (row % 3);
    int c = col - (col % 3);
    for (int i = r; i < r + 3; i++) {
        for (int j = c; j < c + 3; j++) {
            if (puzzle[i][j] == num) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to solve a Sudoku puzzle
int solve(int puzzle[9][9]) {
    // Find the first empty cell
    int row, col;
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (puzzle[row][col] == 0) {
                break;
            }
        }
        if (col < 9) {
            break;
        }
    }
    if (row == 9) {
        // Puzzle is solved
        return 1;
    }

    // Try all numbers from 1 to 9
    for (int num = 1; num <= 9; num++) {
        if (checkRow(row, num, puzzle) == 0 && checkCol(col, num, puzzle) == 0 && checkSubGrid(row, col, num, puzzle) == 0) {
            // Place the number in the cell
            puzzle[row][col] = num;

            // Solve the rest of the puzzle
            if (solve(puzzle)) {
                return 1;
            }

            // Backtrack and try a different number
            puzzle[row][col] = 0;
        }
    }

    // No solution found
    return 0;
}

// Main function to test the Sudoku solver
int main() {
    int puzzle[9][9] = {
        { 3, 0, 6, 5, 0, 8, 4, 0, 0 },
        { 5, 2, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 8, 7, 0, 0, 0, 0, 3, 1 },
        { 0, 0, 3, 0, 1, 0, 0, 8, 0 },
        { 9, 0, 0, 8, 6, 3, 0, 0, 5 },
        { 0, 5, 0, 0, 9, 0, 6, 0, 0 },
        { 1, 3, 0, 0, 0, 0, 2, 5, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 7, 4 },
        { 0, 0, 5, 2, 0, 6, 3, 0, 0 }
    };

    // Solve the puzzle
    if (solve(puzzle)) {
        // Print the solved puzzle
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                printf("%d ", puzzle[i][j]);
            }
            printf("\n");
        }
    } else {
        // No solution found
        printf("No solution found.\n");
    }

    return 0;
}