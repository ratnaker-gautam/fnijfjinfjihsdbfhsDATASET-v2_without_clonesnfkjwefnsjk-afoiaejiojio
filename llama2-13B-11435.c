//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAGIC_NUMBER 42

// Define a structure to represent a matrix
typedef struct {
    int rows;
    int cols;
    double *data;
} matrix_t;

// Define a function to create a matrix with random data
matrix_t *create_random_matrix(int rows, int cols) {
    matrix_t *mat = (matrix_t *)malloc(sizeof(matrix_t));
    mat->rows = rows;
    mat->cols = cols;
    mat->data = (double *)malloc(sizeof(double) * rows * cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            mat->data[i * cols + j] = (double)rand() / RAND_MAX;
        }
    }
    return mat;
}

// Define a function to perform matrix multiplication
matrix_t *multiply_matrices(matrix_t *a, matrix_t *b) {
    int rows_a = a->rows;
    int cols_a = a->cols;
    int rows_b = b->rows;
    int cols_b = b->cols;
    matrix_t *result = (matrix_t *)malloc(sizeof(matrix_t));
    result->rows = rows_a + rows_b - 1;
    result->cols = cols_a + cols_b - 1;
    result->data = (double *)malloc(sizeof(double) * result->rows * result->cols);
    for (int i = 0; i < result->rows; i++) {
        for (int j = 0; j < result->cols; j++) {
            double sum = 0;
            for (int k = 0; k < cols_a; k++) {
                sum += a->data[i * a->cols + k] * b->data[k * b->cols + j];
            }
            result->data[i * result->cols + j] = sum;
        }
    }
    return result;
}

// Define a function to perform matrix addition
matrix_t *add_matrices(matrix_t *a, matrix_t *b) {
    int rows_a = a->rows;
    int cols_a = a->cols;
    int rows_b = b->rows;
    int cols_b = b->cols;
    matrix_t *result = (matrix_t *)malloc(sizeof(matrix_t));
    result->rows = rows_a + rows_b;
    result->cols = cols_a + cols_b;
    result->data = (double *)malloc(sizeof(double) * result->rows * result->cols);
    for (int i = 0; i < result->rows; i++) {
        for (int j = 0; j < result->cols; j++) {
            result->data[i * result->cols + j] = a->data[i * a->cols + j] + b->data[i * b->cols + j];
        }
    }
    return result;
}

int main() {
    matrix_t *a = create_random_matrix(10, 10);
    matrix_t *b = create_random_matrix(10, 10);
    matrix_t *c = multiply_matrices(a, b);
    matrix_t *d = add_matrices(a, b);
    printf("Matrix a: \n");
    print_matrix(a);
    printf("Matrix b: \n");
    print_matrix(b);
    printf("Matrix c: \n");
    print_matrix(c);
    printf("Matrix d: \n");
    print_matrix(d);
    free(a);
    free(b);
    free(c);
    free(d);
    return 0;
}

void print_matrix(matrix_t *mat) {
    for (int i = 0; i < mat->rows; i++) {
        for (int j = 0; j < mat->cols; j++) {
            printf("%.2f ", mat->data[i * mat->cols + j]);
        }
        printf("\n");
    }
}