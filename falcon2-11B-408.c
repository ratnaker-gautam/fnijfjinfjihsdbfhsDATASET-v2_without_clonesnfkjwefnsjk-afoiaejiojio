//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: curious
#include <stdio.h>
#include <stdbool.h>

// Function to solve the Sudoku puzzle
bool solveSudoku(int matrix[9][9]) {
    // Implementation of backtracking algorithm

    // Check row
    for (int i = 0; i < 9; i++) {
        int row[9];
        for (int j = 0; j < 9; j++) {
            row[j] = matrix[i][j];
        }
        bool isRowValid = true;

        // Check if row has duplicate numbers
        for (int k = 0; k < 9; k++) {
            if (row[k] == 0) {
                continue;
            }
            for (int l = k + 1; l < 9; l++) {
                if (row[k] == row[l]) {
                    isRowValid = false;
                    break;
                }
            }
        }

        // Check if row has number in correct position
        for (int j = 0; j < 9; j++) {
            if (matrix[i][j]!= 0) {
                continue;
            }
            for (int k = 0; k < 9; k++) {
                if (row[k] == matrix[i][j]) {
                    isRowValid = false;
                    break;
                }
            }
        }

        // Check if row is valid
        if (isRowValid) {
            // Update the matrix with the valid row
            for (int j = 0; j < 9; j++) {
                matrix[i][j] = row[j];
            }
            return true;
        }
    }

    // Check column
    for (int j = 0; j < 9; j++) {
        int col[9];
        for (int i = 0; i < 9; i++) {
            col[i] = matrix[i][j];
        }
        bool isColValid = true;

        // Check if column has duplicate numbers
        for (int k = 0; k < 9; k++) {
            if (col[k] == 0) {
                continue;
            }
            for (int l = k + 1; l < 9; l++) {
                if (col[k] == col[l]) {
                    isColValid = false;
                    break;
                }
            }
        }

        // Check if column has number in correct position
        for (int i = 0; i < 9; i++) {
            if (matrix[i][j]!= 0) {
                continue;
            }
            for (int k = 0; k < 9; k++) {
                if (col[k] == matrix[i][j]) {
                    isColValid = false;
                    break;
                }
            }
        }

        // Check if column is valid
        if (isColValid) {
            // Update the matrix with the valid column
            for (int i = 0; i < 9; i++) {
                matrix[i][j] = col[i];
            }
            return true;
        }
    }

    // Check sub-matrix
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            int subMatrix[3][3];
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    subMatrix[i][j] = matrix[r * 3 + i][c * 3 + j];
                }
            }
            bool isSubMatrixValid = true;

            // Check if sub-matrix has duplicate numbers
            for (int k = 0; k < 9; k++) {
                if (subMatrix[k / 3][k % 3] == 0) {
                    continue;
                }
                for (int l = k + 1; l < 9; l++) {
                    if (subMatrix[k / 3][k % 3] == subMatrix[l / 3][l % 3]) {
                        isSubMatrixValid = false;
                        break;
                    }
                }
            }

            // Check if sub-matrix has number in correct position
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (matrix[r * 3 + i][c * 3 + j]!= 0) {
                        continue;
                    }
                    for (int k = 0; k < 9; k++) {
                        if (subMatrix[k / 3][k % 3] == matrix[r * 3 + i][c * 3 + j]) {
                            isSubMatrixValid = false;
                            break;
                        }
                    }
                }
            }

            // Check if sub-matrix is valid
            if (isSubMatrixValid) {
                // Update the matrix with the valid sub-matrix
                for (int i = 0; i < 3; i++) {
                    for (int j = 0; j < 3; j++) {
                        matrix[r * 3 + i][c * 3 + j] = subMatrix[i][j];
                    }
                }
                return true;
            }
        }
    }

    // Backtrack and try another number
    return false;
}

int main() {
    // Create a 9x9 matrix with all values set to 0
    int matrix[9][9] = { {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0} };

    // Call the solveSudoku function
    bool isSolved = solveSudoku(matrix);

    // Print the result
    if (isSolved) {
        printf("Sudoku solved!\n");
    } else {
        printf("No solution found.\n");
    }

    return 0;
}