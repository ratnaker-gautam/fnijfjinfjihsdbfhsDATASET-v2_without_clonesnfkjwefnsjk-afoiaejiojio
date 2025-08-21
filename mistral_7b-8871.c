//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3

typedef struct {
    float data[SIZE][SIZE];
} Matrix;

void print_matrix(const Matrix *matrix) {
    int row, col;

    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            printf("%.2f ", matrix->data[row][col]);
        }
        printf("\n");
    }
    printf("\n");
}

Matrix add_matrices(const Matrix *matrix1, const Matrix *matrix2) {
    Matrix result;
    int row, col;

    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            result.data[row][col] = matrix1->data[row][col] + matrix2->data[row][col];
        }
    }
    return result;
}

Matrix multiply_matrices(const Matrix *matrix1, const Matrix *matrix2) {
    Matrix result;
    int row1, col1, row2, col2;
    float sum;

    for (row1 = 0; row1 < SIZE; row1++) {
        for (col1 = 0; col1 < SIZE; col1++) {
            sum = 0.0;
            for (row2 = 0; row2 < SIZE; row2++) {
                sum += matrix1->data[row1][row2] * matrix2->data[row2][col1];
            }
            result.data[row1][col1] = sum;
        }
    }
    return result;
}

int main() {
    Matrix matrix1, matrix2, sum, product;

    // Initialize matrices
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix1.data[i][j] = (i + 1) * 5.0;
            matrix2.data[i][j] = (j + 1) * 3.0;
        }
    }

    // Print matrices
    printf("Matrix 1:\n");
    print_matrix(&matrix1);

    printf("Matrix 2:\n");
    print_matrix(&matrix2);

    // Add matrices
    sum = add_matrices(&matrix1, &matrix2);

    printf("Sum of matrices:\n");
    print_matrix(&sum);

    // Multiply matrices
    product = multiply_matrices(&matrix1, &matrix2);

    printf("Product of matrices:\n");
    print_matrix(&product);

    return 0;
}