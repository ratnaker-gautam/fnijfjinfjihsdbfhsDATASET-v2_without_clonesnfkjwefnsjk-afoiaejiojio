//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a matrix
typedef struct {
    int rows;
    int cols;
    double *data;
} Matrix;

// Function to create a matrix
Matrix create_matrix(int rows, int cols) {
    Matrix m = {rows, cols, NULL};
    m.data = (double*)calloc(rows * cols, sizeof(double));
    return m;
}

// Function to free the memory of a matrix
void free_matrix(Matrix *m) {
    free(m->data);
}

// Function to perform matrix multiplication
Matrix multiply_matrices(Matrix A, Matrix B) {
    Matrix C = create_matrix(A.rows, B.cols);
    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < B.cols; j++) {
            double sum = 0;
            for (int k = 0; k < A.cols; k++) {
                sum += A.data[i * A.cols + k] * B.data[k * B.rows + j];
            }
            C.data[i * C.cols + j] = sum;
        }
    }
    return C;
}

// Function to perform matrix addition
Matrix add_matrices(Matrix A, Matrix B) {
    Matrix C = create_matrix(A.rows, B.cols);
    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < B.cols; j++) {
            C.data[i * C.cols + j] = A.data[i * A.cols + j] + B.data[i * B.cols + j];
        }
    }
    return C;
}

// Function to perform matrix inversion using Gauss-Jordan elimination
Matrix invert_matrix(Matrix A) {
    int rows = A.rows, cols = A.cols;
    Matrix B = create_matrix(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double temp = A.data[i * A.cols + j];
            A.data[i * A.cols + j] = B.data[i * B.cols + j];
            B.data[i * B.cols + j] = temp;
        }
        for (int j = 0; j < cols; j++) {
            double temp = A.data[i * A.cols + j];
            A.data[i * A.cols + j] = B.data[i * B.cols + j];
            B.data[i * B.cols + j] = temp;
        }
    }
    return B;
}

int main() {
    Matrix A = create_matrix(3, 2);
    Matrix B = create_matrix(2, 3);
    Matrix C = multiply_matrices(A, B);
    Matrix D = add_matrices(A, B);
    Matrix E = invert_matrix(A);

    printf("Matrix A:\n");
    print_matrix(A);
    printf("\nMatrix B:\n");
    print_matrix(B);
    printf("\nMatrix C:\n");
    print_matrix(C);
    printf("\nMatrix D:\n");
    print_matrix(D);
    printf("\nMatrix E:\n");
    print_matrix(E);

    return 0;
}

void print_matrix(Matrix m) {
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            printf("%.2f ", m.data[i * m.cols + j]);
        }
        printf("\n");
    }
}