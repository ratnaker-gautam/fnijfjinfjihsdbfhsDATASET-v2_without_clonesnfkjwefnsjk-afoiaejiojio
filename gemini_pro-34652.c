//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ROWS 10
#define MAX_COLS 10

// Function to find the determinant of a matrix
double determinant(double matrix[MAX_ROWS][MAX_COLS], int rows, int cols) {
    double det = 0;
    if (rows != cols) {
        return det;
    }
    if (rows == 1) {
        return matrix[0][0];
    }
    for (int i = 0; i < rows; i++) {
        double submatrix[MAX_ROWS][MAX_COLS];
        for (int j = 1; j < rows; j++) {
            for (int k = 0; k < cols; k++) {
                if (k < i) {
                    submatrix[j - 1][k] = matrix[j][k];
                } else if (k > i) {
                    submatrix[j - 1][k - 1] = matrix[j][k];
                }
            }
        }
        det += pow(-1, i) * matrix[0][i] * determinant(submatrix, rows - 1, cols - 1);
    }
    return det;
}

// Function to find the inverse of a matrix
void inverse(double matrix[MAX_ROWS][MAX_COLS], int rows, int cols, double inverse[MAX_ROWS][MAX_COLS]) {
    double det = determinant(matrix, rows, cols);
    if (det == 0) {
        return;
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double submatrix[MAX_ROWS][MAX_COLS];
            for (int k = 0; k < rows; k++) {
                for (int l = 0; l < cols; l++) {
                    if (k != i && l != j) {
                        submatrix[k - 1][l - 1] = matrix[k][l];
                    }
                }
            }
            inverse[i][j] = pow(-1, i + j) * determinant(submatrix, rows - 1, cols - 1) / det;
        }
    }
}

// Function to multiply two matrices
void multiply(double matrix1[MAX_ROWS][MAX_COLS], int rows1, int cols1, double matrix2[MAX_ROWS][MAX_COLS], int rows2, int cols2, double result[MAX_ROWS][MAX_COLS]) {
    if (cols1 != rows2) {
        return;
    }
    for (int i = 0; i < rows1; i++) {
        for (int j = 0; j < cols2; j++) {
            result[i][j] = 0;
            for (int k = 0; k < cols1; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

// Function to print a matrix
void print_matrix(double matrix[MAX_ROWS][MAX_COLS], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%f ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Define the first matrix
    double matrix1[MAX_ROWS][MAX_COLS] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    // Define the second matrix
    double matrix2[MAX_ROWS][MAX_COLS] = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}
    };

    // Find the determinant of the first matrix
    double det = determinant(matrix1, 3, 3);
    printf("Determinant of the first matrix: %f\n", det);

    // Find the inverse of the first matrix
    double inverse1[MAX_ROWS][MAX_COLS];
    inverse(matrix1, 3, 3, inverse1);
    printf("Inverse of the first matrix:\n");
    print_matrix(inverse1, 3, 3);

    // Multiply the two matrices
    double result[MAX_ROWS][MAX_COLS];
    multiply(matrix1, 3, 3, matrix2, 3, 3, result);
    printf("Product of the two matrices:\n");
    print_matrix(result, 3, 3);

    return 0;
}