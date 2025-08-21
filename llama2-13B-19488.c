//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a matrix
typedef struct {
    int rows;
    int cols;
    double *data;
} matrix;

// Function to initialize a matrix with random values
matrix init_matrix(int rows, int cols) {
    matrix m;
    m.rows = rows;
    m.cols = cols;
    m.data = (double *)calloc(rows * cols, sizeof(double));
    for (int i = 0; i < rows * cols; i++) {
        m.data[i] = (double)(rand() % 100) - 50;
    }
    return m;
}

// Function to perform matrix multiplication
matrix multiply_matrices(matrix a, matrix b) {
    matrix c;
    c.rows = a.rows;
    c.cols = b.cols;
    c.data = (double *)calloc(c.rows * c.cols, sizeof(double));
    for (int i = 0; i < c.rows; i++) {
        for (int j = 0; j < c.cols; j++) {
            double sum = 0;
            for (int k = 0; k < a.cols; k++) {
                sum += a.data[i * a.cols + k] * b.data[k * b.cols + j];
            }
            c.data[i * c.cols + j] = sum;
        }
    }
    return c;
}

// Function to perform matrix addition
matrix add_matrices(matrix a, matrix b) {
    matrix c;
    c.rows = a.rows;
    c.cols = a.cols;
    c.data = (double *)calloc(c.rows * c.cols, sizeof(double));
    for (int i = 0; i < c.rows; i++) {
        for (int j = 0; j < c.cols; j++) {
            c.data[i * c.cols + j] = a.data[i * a.cols + j] + b.data[i * b.cols + j];
        }
    }
    return c;
}

int main() {
    matrix a = init_matrix(3, 4);
    matrix b = init_matrix(3, 4);
    matrix c = add_matrices(a, b);
    matrix d = multiply_matrices(a, b);

    printf("a = \n");
    print_matrix(a);
    printf("b = \n");
    print_matrix(b);
    printf("c = \n");
    print_matrix(c);
    printf("d = \n");
    print_matrix(d);

    return 0;
}

void print_matrix(matrix m) {
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            printf("%.2f ", m.data[i * m.cols + j]);
        }
        printf("\n");
    }
}