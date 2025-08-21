//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum size of the matrices
#define MAX_SIZE 100

// Define the data type for the matrices
typedef int matrix[MAX_SIZE][MAX_SIZE];

// Generate a random matrix
void generate_matrix(matrix m, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            m[i][j] = rand() % 100;
        }
    }
}

// Print a matrix
void print_matrix(matrix m, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", m[i][j]);
        }
        printf("\n");
    }
}

// Add two matrices
void add_matrices(matrix m1, matrix m2, matrix result, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            result[i][j] = m1[i][j] + m2[i][j];
        }
    }
}

// Subtract two matrices
void subtract_matrices(matrix m1, matrix m2, matrix result, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            result[i][j] = m1[i][j] - m2[i][j];
        }
    }
}

// Multiply two matrices
void multiply_matrices(matrix m1, matrix m2, matrix result, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            result[i][j] = 0;
            for (int k = 0; k < size; k++) {
                result[i][j] += m1[i][k] * m2[k][j];
            }
        }
    }
}

// Transpose a matrix
void transpose_matrix(matrix m, matrix result, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            result[i][j] = m[j][i];
        }
    }
}

// Find the determinant of a matrix
int determinant(matrix m, int size) {
    if (size == 1) {
        return m[0][0];
    } else {
        int det = 0;
        for (int i = 0; i < size; i++) {
            matrix submatrix;
            for (int j = 1; j < size; j++) {
                for (int k = 0; k < size; k++) {
                    if (k == i) {
                        continue;
                    }
                    submatrix[j - 1][k] = m[j][k];
                }
            }
            det += pow(-1, i) * m[0][i] * determinant(submatrix, size - 1);
        }
        return det;
    }
}

// Find the inverse of a matrix
void inverse_matrix(matrix m, matrix result, int size) {
    int det = determinant(m, size);
    if (det == 0) {
        printf("The matrix is not invertible.\n");
        return;
    }
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matrix submatrix;
            int sign = pow(-1, i + j);
            for (int k = 0; k < size; k++) {
                if (k == i) {
                    continue;
                }
                for (int l = 0; l < size; l++) {
                    if (l == j) {
                        continue;
                    }
                    submatrix[k - 1][l] = m[k][l];
                }
            }
            result[i][j] = sign * determinant(submatrix, size - 1) / det;
        }
    }
}

// Solve a system of linear equations
void solve_equations(matrix m, matrix b, matrix x, int size) {
    matrix inverse;
    inverse_matrix(m, inverse, size);
    multiply_matrices(inverse, b, x, size);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Declare the matrices
    matrix m1, m2, result;

    // Initialize the matrices
    generate_matrix(m1, 3);
    generate_matrix(m2, 3);

    // Print the matrices
    printf("Matrix 1:\n");
    print_matrix(m1, 3);
    printf("\n");
    printf("Matrix 2:\n");
    print_matrix(m2, 3);
    printf("\n");

    // Add the matrices
    add_matrices(m1, m2, result, 3);
    printf("Sum of the matrices:\n");
    print_matrix(result, 3);
    printf("\n");

    // Subtract the matrices
    subtract_matrices(m1, m2, result, 3);
    printf("Difference of the matrices:\n");
    print_matrix(result, 3);
    printf("\n");

    // Multiply the matrices
    multiply_matrices(m1, m2, result, 3);
    printf("Product of the matrices:\n");
    print_matrix(result, 3);
    printf("\n");

    // Transpose the matrices
    transpose_matrix(m1, result, 3);
    printf("Transpose of Matrix 1:\n");
    print_matrix(result, 3);
    printf("\n");
    transpose_matrix(m2, result, 3);
    printf("Transpose of Matrix 2:\n");
    print_matrix(result, 3);
    printf("\n");

    // Find the determinant of the matrices
    int det1 = determinant(m1, 3);
    int det2 = determinant(m2, 3);
    printf("Determinant of Matrix 1: %d\n", det1);
    printf("Determinant of Matrix 2: %d\n", det2);

    // Find the inverse of the matrices
    inverse_matrix(m1, result, 3);
    printf("Inverse of Matrix 1:\n");
    print_matrix(result, 3);
    printf("\n");
    inverse_matrix(m2, result, 3);
    printf("Inverse of Matrix 2:\n");
    print_matrix(result, 3);
    printf("\n");

    // Solve a system of linear equations
    matrix b = {{1}, {2}, {3}};
    matrix x;
    solve_equations(m1, b, x, 3);
    printf("Solution to the system of linear equations:\n");
    print_matrix(x, 3);
    printf("\n");

    return 0;
}