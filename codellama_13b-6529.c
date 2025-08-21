//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: satisfied
/*
 * Matrix Operations Example Program
 *
 * This program performs basic matrix operations such as addition,
 * subtraction, multiplication, and transposition.
 */

#include <stdio.h>
#include <stdlib.h>

#define MATRIX_SIZE 3

// Matrix data structure
typedef struct {
    int rows;
    int cols;
    int **data;
} Matrix;

// Matrix addition
Matrix matrix_add(Matrix a, Matrix b) {
    Matrix result;
    result.rows = a.rows;
    result.cols = a.cols;
    result.data = (int **)malloc(a.rows * sizeof(int *));
    for (int i = 0; i < a.rows; i++) {
        result.data[i] = (int *)malloc(a.cols * sizeof(int));
        for (int j = 0; j < a.cols; j++) {
            result.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }
    return result;
}

// Matrix subtraction
Matrix matrix_sub(Matrix a, Matrix b) {
    Matrix result;
    result.rows = a.rows;
    result.cols = a.cols;
    result.data = (int **)malloc(a.rows * sizeof(int *));
    for (int i = 0; i < a.rows; i++) {
        result.data[i] = (int *)malloc(a.cols * sizeof(int));
        for (int j = 0; j < a.cols; j++) {
            result.data[i][j] = a.data[i][j] - b.data[i][j];
        }
    }
    return result;
}

// Matrix multiplication
Matrix matrix_mul(Matrix a, Matrix b) {
    Matrix result;
    result.rows = a.rows;
    result.cols = b.cols;
    result.data = (int **)malloc(a.rows * sizeof(int *));
    for (int i = 0; i < a.rows; i++) {
        result.data[i] = (int *)malloc(b.cols * sizeof(int));
        for (int j = 0; j < b.cols; j++) {
            result.data[i][j] = 0;
            for (int k = 0; k < a.cols; k++) {
                result.data[i][j] += a.data[i][k] * b.data[k][j];
            }
        }
    }
    return result;
}

// Matrix transposition
Matrix matrix_transpose(Matrix a) {
    Matrix result;
    result.rows = a.cols;
    result.cols = a.rows;
    result.data = (int **)malloc(a.cols * sizeof(int *));
    for (int i = 0; i < a.cols; i++) {
        result.data[i] = (int *)malloc(a.rows * sizeof(int));
        for (int j = 0; j < a.rows; j++) {
            result.data[i][j] = a.data[j][i];
        }
    }
    return result;
}

int main() {
    // Initialize matrices
    Matrix a = {3, 2, (int **)malloc(3 * sizeof(int *))};
    a.data[0] = (int *)malloc(2 * sizeof(int));
    a.data[1] = (int *)malloc(2 * sizeof(int));
    a.data[2] = (int *)malloc(2 * sizeof(int));
    a.data[0][0] = 1;
    a.data[0][1] = 2;
    a.data[1][0] = 3;
    a.data[1][1] = 4;
    a.data[2][0] = 5;
    a.data[2][1] = 6;

    Matrix b = {3, 2, (int **)malloc(3 * sizeof(int *))};
    b.data[0] = (int *)malloc(2 * sizeof(int));
    b.data[1] = (int *)malloc(2 * sizeof(int));
    b.data[2] = (int *)malloc(2 * sizeof(int));
    b.data[0][0] = 7;
    b.data[0][1] = 8;
    b.data[1][0] = 9;
    b.data[1][1] = 10;
    b.data[2][0] = 11;
    b.data[2][1] = 12;

    // Perform matrix operations
    Matrix c = matrix_add(a, b);
    Matrix d = matrix_sub(a, b);
    Matrix e = matrix_mul(a, b);
    Matrix f = matrix_transpose(a);

    // Print results
    printf("Matrix A:\n");
    print_matrix(a);
    printf("Matrix B:\n");
    print_matrix(b);
    printf("Matrix A + Matrix B:\n");
    print_matrix(c);
    printf("Matrix A - Matrix B:\n");
    print_matrix(d);
    printf("Matrix A * Matrix B:\n");
    print_matrix(e);
    printf("Matrix A^T:\n");
    print_matrix(f);

    return 0;
}

// Print matrix function
void print_matrix(Matrix a) {
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            printf("%d ", a.data[i][j]);
        }
        printf("\n");
    }
}