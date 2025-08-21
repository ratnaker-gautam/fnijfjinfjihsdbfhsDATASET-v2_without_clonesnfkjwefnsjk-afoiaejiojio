//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: Romeo and Juliet
#include <stdio.h>

int main() {
    int matrix[9][9];
    int i, j;
    int n;
    int value;
    
    printf("Enter the dimensions of the Sudoku board: ");
    scanf("%d", &n);
    
    printf("Enter the values of the Sudoku board:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }
    
    printf("The Sudoku board is:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
    
    // Solve the Sudoku board using backtracking algorithm
    
    solveSudoku(matrix, n);
    
    printf("The solved Sudoku board is:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
    
    return 0;
}

void solveSudoku(int matrix[9][9], int n) {
    int row, col, value;
    
    for (row = 0; row < n; row++) {
        for (col = 0; col < n; col++) {
            if (matrix[row][col] == 0) {
                for (value = 1; value <= 9; value++) {
                    if (isValid(matrix, row, col, value)) {
                        matrix[row][col] = value;
                        solveSudoku(matrix, n);
                        if (checkSolution(matrix, n)) {
                            break;
                        }
                        matrix[row][col] = 0;
                    }
                }
                if (matrix[row][col] == 0) {
                    return;
                }
            }
        }
    }
}

int isValid(int matrix[9][9], int row, int col, int value) {
    int i, j;
    
    for (i = 0; i < 9; i++) {
        if (matrix[i][col] == value) {
            return 0;
        }
    }
    
    for (j = 0; j < 9; j++) {
        if (matrix[row][j] == value) {
            return 0;
        }
    }
    
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (matrix[i][j] == value && i!= row && j!= col) {
                return 0;
            }
        }
    }
    
    return 1;
}

int checkSolution(int matrix[9][9], int n) {
    int i, j;
    
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (matrix[i][j] == 0) {
                return 0;
            }
        }
    }
    
    return 1;
}